#include "citation_graph/citation_graph.hpp"

#include <charconv>
#include <filesystem>
#include <fstream>
#include <string_view>

namespace
{

namespace fs = std::filesystem;

/**
 * The official ogbn-arxiv download keeps edge.csv and node_year.csv in raw/ and
 * nodeidx2paperid.csv in mapping/, while titleabs.tsv is downloaded separately and
 * placed in the top folder. Searching all three spots means the user does not
 * have to rearrange the files.
 */
std::string locateFile(const std::string& directory, const std::string& fileName)
{
    for (const char* subfolder : {"", "raw", "mapping"})
    {
        const fs::path candidate = fs::path(directory) / subfolder / fileName;
        if (fs::exists(candidate))
        {
            return candidate.string();
        }
    }
    return "";
}

void stripCarriageReturn(std::string& line)
{
    if (!line.empty() && line.back() == '\r')
    {
        line.pop_back();
    }
}

/**
 * Uses std::from_chars rather than std::stoi because it does not throw, which lets
 * the loaders skip header lines and malformed rows with a simple check.
 */
bool parseInteger(std::string_view text, long long& value)
{
    const char* end = text.data() + text.size();
    const std::from_chars_result result = std::from_chars(text.data(), end, value);
    return result.ec == std::errc() && result.ptr == end;
}

/** @brief Parses a "first,second" line into two integers. */
bool parseIntegerPair(const std::string& line, long long& first, long long& second)
{
    const std::size_t comma = line.find(',');
    if (comma == std::string::npos)
    {
        return false;
    }
    const std::string_view text(line);
    return parseInteger(text.substr(0, comma), first) && parseInteger(text.substr(comma + 1), second);
}

} 

/**
 * node_year.csv and edge.csv are required. If the title files
 * are missing, the graph still works and every paper is named "Paper <id>".
 * Years must be loaded first because the edge loader uses the paper count to
 * validate identifiers.
 */
bool CitationGraph::load(const std::string& dataDirectory, std::string& errorMessage)
{
    const std::string yearsPath = locateFile(dataDirectory, "node_year.csv");
    const std::string edgesPath = locateFile(dataDirectory, "edge.csv");
    if (yearsPath.empty() || edgesPath.empty())
    {
        errorMessage = "Could not find node_year.csv and edge.csv in '" + dataDirectory + "'. Make sure the dataset's .gz files are decompressed.";
        return false;
    }

    if (!loadYears(yearsPath, errorMessage) || !loadEdges(edgesPath, errorMessage))
    {
        return false;
    }

    hasTitles_ = loadTitles(locateFile(dataDirectory, "nodeidx2paperid.csv"), locateFile(dataDirectory, "titleabs.tsv"));

    for (std::size_t id = 0; id < papers_.size(); ++id)
    {
        if (papers_[id].title.empty())
        {
            papers_[id].title = "Paper " + std::to_string(id);
        }
    }
    return true;
}

int CitationGraph::paperCount() const
{
    return static_cast<int>(papers_.size());
}

std::size_t CitationGraph::citationCount() const
{
    return citationCount_;
}

bool CitationGraph::hasTitles() const
{
    return hasTitles_;
}

bool CitationGraph::isValidPaper(int paperId) const
{
    return paperId >= 0 && paperId < paperCount();
}

const Paper& CitationGraph::paper(int paperId) const
{
    return papers_[paperId];
}

/**
 * Returns a reference instead of a copy so graph traversals do not copy a list
 * for every visited paper. Papers with no entry in the map get a shared empty
 * list, which also avoids inserting into the map from a const function.
 */
const std::vector<int>& CitationGraph::references(int paperId) const
{
    static const std::vector<int> none;
    const auto found = references_.find(paperId);
    return found == references_.end() ? none : found->second;
}

const std::vector<int>& CitationGraph::citedBy(int paperId) const
{
    static const std::vector<int> none;
    const auto found = citedBy_.find(paperId);
    return found == citedBy_.end() ? none : found->second;
}

bool CitationGraph::loadYears(const std::string& path, std::string& errorMessage)
{
    std::ifstream file(path);
    if (!file)
    {
        errorMessage = "Cannot open " + path;
        return false;
    }

    std::string line;
    while (std::getline(file, line))
    {
        stripCarriageReturn(line);
        long long year = 0;
        if (!parseInteger(line, year))
        {
            continue;
        }
        Paper paper;
        paper.year = static_cast<int>(year);
        papers_.push_back(paper);
    }

    if (papers_.empty())
    {
        errorMessage = path + " does not contain any papers.";
        return false;
    }
    return true;
}

/**
 * Each "source,target" line means that source cites target. The edge is stored
 * twice, once in references_ and once reversed in citedBy_, so that both
 * directions can be followed without scanning the whole graph.
 */
bool CitationGraph::loadEdges(const std::string& path, std::string& errorMessage)
{
    std::ifstream file(path);
    if (!file)
    {
        errorMessage = "Cannot open " + path;
        return false;
    }

    // Reserving up front avoids repeated rehashing while about 1.1 million edges are inserted.
    references_.reserve(papers_.size());
    citedBy_.reserve(papers_.size());

    std::string line;
    while (std::getline(file, line))
    {
        stripCarriageReturn(line);
        long long source = 0;
        long long target = 0;
        if (!parseIntegerPair(line, source, target))
        {
            continue;
        }
        if (!isValidPaper(static_cast<int>(source)) || !isValidPaper(static_cast<int>(target)))
        {
            errorMessage = "Edge '" + line + "' refers to a paper that is not in node_year.csv.";
            return false;
        }
        references_[static_cast<int>(source)].push_back(static_cast<int>(target));
        citedBy_[static_cast<int>(target)].push_back(static_cast<int>(source));
        ++citationCount_;
    }
    return true;
}

/**
 * The title file is keyed by Microsoft Academic Graph (MAG) paper ids, not by
 * node index, so nodeidx2paperid.csv is read first to translate between them.
 * The title file is large, so it is read line by line and only the title column
 * is kept.
 */
bool CitationGraph::loadTitles(const std::string& mappingPath, const std::string& titlesPath)
{
    std::ifstream mappingFile(mappingPath);
    std::ifstream titlesFile(titlesPath);
    if (!mappingFile || !titlesFile)
    {
        return false;
    }

    std::unordered_map<long long, int> nodeOfMagId;
    nodeOfMagId.reserve(papers_.size());

    std::string line;
    while (std::getline(mappingFile, line))
    {
        stripCarriageReturn(line);
        long long node = 0;
        long long magId = 0;
        if (parseIntegerPair(line, node, magId) && isValidPaper(static_cast<int>(node)))
        {
            nodeOfMagId[magId] = static_cast<int>(node);
        }
    }

    while (std::getline(titlesFile, line))
    {
        const std::size_t firstTab = line.find('\t');
        if (firstTab == std::string::npos)
        {
            continue;
        }
        long long magId = 0;
        if (!parseInteger(std::string_view(line).substr(0, firstTab), magId))
        {
            continue;
        }
        const auto found = nodeOfMagId.find(magId);
        if (found == nodeOfMagId.end())
        {
            continue;
        }
        
        const std::size_t secondTab = line.find('\t', firstTab + 1);
        const std::size_t titleEnd = (secondTab == std::string::npos) ? line.size() : secondTab;
        papers_[found->second].title = line.substr(firstTab + 1, titleEnd - firstTab - 1);
    }
    return true;
}