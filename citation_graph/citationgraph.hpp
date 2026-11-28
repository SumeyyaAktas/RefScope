#ifndef CITATION_GRAPH_H
#define CITATION_GRAPH_H

#include <string>
#include <unordered_map>
#include <vector>

struct Paper
{
    int year = 0;
    std::string title;
};

/**
 * @brief Directed citation graph. An edge A -> B means "paper A cites paper B". 
 * 
 * Papers are identified by their ogbn-arxiv node index (0 .. paperCount - 1).
 * Two adjacency lists are kept so that both directions can be explored quickly.
 */
class CitationGraph
{
public:
    bool load(const std::string& dataDirectory, std::string& errorMessage);

    int paperCount() const;
    std::size_t citationCount() const;
    bool hasTitles() const;
    bool isValidPaper(int paperId) const;

    const Paper& paper(int paperId) const;

    /** Papers cited by the given paper. */
    const std::vector<int>& references(int paperId) const;

    /** Papers that cite the given paper. */
    const std::vector<int>& citedBy(int paperId) const;

private:
    bool loadYears(const std::string& path, std::string& errorMessage);
    bool loadEdges(const std::string& path, std::string& errorMessage);
    bool loadTitles(const std::string& mappingPath, const std::string& titlesPath);

    std::vector<Paper> papers_;
    std::unordered_map<int, std::vector<int>> references_;
    std::unordered_map<int, std::vector<int>> citedBy_;
    std::size_t citationCount_ = 0;
    bool hasTitles_ = false;
};

#endif