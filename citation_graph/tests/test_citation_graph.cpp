#include "citation_graph/citation_graph.hpp"

#include <cassert>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

namespace fs = std::filesystem;

namespace
{

// RAII helper that creates and cleans up a temporary dataset directory.
class TempDataset
{
public:
    TempDataset()
    {
        static int counter = 0;
        root_ = fs::temp_directory_path() / ("refscope_graph_test_" + std::to_string(counter++));
        fs::remove_all(root_);
        fs::create_directories(root_);
    }

    ~TempDataset()
    {
        fs::remove_all(root_);
    }

    void write(const std::string& relativePath, const std::string& content) const
    {
        const fs::path path = root_ / relativePath;
        fs::create_directories(path.parent_path());
        std::ofstream file(path, std::ios::binary);
        file << content;
    }

    std::string path() const
    {
        return root_.string();
    }

private:
    fs::path root_;
};

void writeBasicDataset(const TempDataset& dataset)
{
    dataset.write("node_year.csv", "2001\n2002\n2003\n2004\n");
    dataset.write("edge.csv", "0,1\n0,2\n1,2\n3,2\n");
}

// Verifies paper count, citation count, and publication years.
void testLoadsCountsAndYears()
{
    TempDataset dataset;
    writeBasicDataset(dataset);

    CitationGraph graph;
    std::string error;
    assert(graph.load(dataset.path(), error));

    assert(graph.paperCount() == 4);
    assert(graph.citationCount() == 4);
    assert(graph.paper(0).year == 2001);
    assert(graph.paper(3).year == 2004);
}

// Verifies outgoing references and incoming citations.
void testReferencesAndCitedBy()
{
    TempDataset dataset;
    writeBasicDataset(dataset);

    CitationGraph graph;
    std::string error;
    assert(graph.load(dataset.path(), error));

    assert((graph.references(0) == std::vector<int>{1, 2}));
    
    assert((graph.citedBy(2) == std::vector<int>{0, 1, 3}));
    assert((graph.citedBy(1) == std::vector<int>{0}));
}

// Verifies isolated/sink/source papers return empty adjacency vectors.
void testPapersWithoutLinksReturnEmptyLists()
{
    TempDataset dataset;
    writeBasicDataset(dataset);

    CitationGraph graph;
    std::string error;
    assert(graph.load(dataset.path(), error));

    assert(graph.references(2).empty());
    assert(graph.citedBy(0).empty());
}

// Verifies valid and out-of-range paper ID checks.
void testIsValidPaperBounds()
{
    TempDataset dataset;
    writeBasicDataset(dataset);

    CitationGraph graph;
    std::string error;
    assert(graph.load(dataset.path(), error));

    assert(graph.isValidPaper(0));
    assert(graph.isValidPaper(3));
    assert(!graph.isValidPaper(-1));
    assert(!graph.isValidPaper(4));
}

// Verifies headers, blank lines, and CRLF line endings are handled.
void testHeaderBlankLinesAndWindowsLineEndingsAreHandled()
{
    TempDataset dataset;
    dataset.write("node_year.csv", "year\r\n2001\r\n2002\r\n");
    dataset.write("edge.csv", "source,target\r\n\r\n0,1\r\n");

    CitationGraph graph;
    std::string error;
    assert(graph.load(dataset.path(), error));

    assert(graph.paperCount() == 2);
    assert(graph.paper(1).year == 2002);
    assert(graph.citationCount() == 1);
    assert((graph.references(0) == std::vector<int>{1}));
}

// Verifies loading files from raw/ and mapping/ subfolders and titleabs.tsv.
void testFilesInRawAndMappingSubfolders()
{
    TempDataset dataset;
    dataset.write("raw/node_year.csv", "2001\n2002\n");
    dataset.write("raw/edge.csv", "1,0\n");
    dataset.write("mapping/nodeidx2paperid.csv", "node idx,paper id\n0,500\n1,600\n");
    dataset.write("titleabs.tsv", "500\tFirst title\tabstract\n600\tSecond title\tabstract\n");

    CitationGraph graph;
    std::string error;
    assert(graph.load(dataset.path(), error));

    assert(graph.paperCount() == 2);
    assert(graph.hasTitles());
    assert(graph.paper(0).title == "First title");
    assert(graph.paper(1).title == "Second title");
}

// Verifies fallback titles for papers without title mappings.
void testUnmappedPapersGetFallbackTitle()
{
    TempDataset dataset;
    writeBasicDataset(dataset);

    dataset.write("nodeidx2paperid.csv", "0,500\n1,600\n");
    dataset.write("titleabs.tsv", "500\tTitle A\tabstract\n600\tTitle B\n999\tUnknown paper\tabstract\n");

    CitationGraph graph;
    std::string error;
    assert(graph.load(dataset.path(), error));

    assert(graph.hasTitles());
    assert(graph.paper(0).title == "Title A");
    assert(graph.paper(1).title == "Title B");
    assert(graph.paper(2).title == "Paper 2");
    assert(graph.paper(3).title == "Paper 3");
}

// Verifies graph still loads with default titles when title files are missing.
void testMissingTitleFilesStillLoads()
{
    TempDataset dataset;
    writeBasicDataset(dataset);

    CitationGraph graph;
    std::string error;
    assert(graph.load(dataset.path(), error));

    assert(!graph.hasTitles());
    assert(graph.paper(0).title == "Paper 0");
    assert(graph.paper(3).title == "Paper 3");
}

// Verifies missing required files or directories return an error.
void testMissingRequiredFilesFails()
{
    TempDataset dataset;
    dataset.write("node_year.csv", "2001\n");

    CitationGraph graph;
    std::string error;
    assert(!graph.load(dataset.path(), error));
    assert(!error.empty());

    CitationGraph other;
    std::string otherError;
    assert(!other.load("this/folder/does/not/exist", otherError));
    assert(!otherError.empty());
}

// Verifies an empty node_year.csv fails to load.
void testEmptyYearFileFails()
{
    TempDataset dataset;
    dataset.write("node_year.csv", "");
    dataset.write("edge.csv", "");

    CitationGraph graph;
    std::string error;
    assert(!graph.load(dataset.path(), error));
    assert(!error.empty());
}

// Verifies edges referencing unknown paper IDs fail and report the edge.
void testEdgeToUnknownPaperFails()
{
    TempDataset dataset;
    dataset.write("node_year.csv", "2001\n2002\n");
    dataset.write("edge.csv", "0,1\n1,7\n");

    CitationGraph graph;
    std::string error;
    assert(!graph.load(dataset.path(), error));
    assert(error.find("1,7") != std::string::npos);
}

} 

int main()
{
    testLoadsCountsAndYears();
    testReferencesAndCitedBy();
    testPapersWithoutLinksReturnEmptyLists();
    testIsValidPaperBounds();
    testHeaderBlankLinesAndWindowsLineEndingsAreHandled();
    testFilesInRawAndMappingSubfolders();
    testUnmappedPapersGetFallbackTitle();
    testMissingTitleFilesStillLoads();
    testMissingRequiredFilesFails();
    testEmptyYearFileFails();
    testEdgeToUnknownPaperFails();

    std::cout << "All CitationGraph tests passed.\n";
    return 0;
}