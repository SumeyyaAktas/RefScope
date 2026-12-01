<div align="center">

  # RefScope

 </div>

<div align="center">
</div>

RefScope is a C++ console application that helps users understand how academic papers are connected through citations, using the [ogbn-arxiv](https://ogb.stanford.edu/docs/nodeprop/#ogbn-arxiv) dataset (about 169,343 papers and 1,166,243 citations). The citation network is stored as a directed graph using adjacency lists, with a reverse adjacency list so that both the papers a paper cites and the papers that cite it can be explored quickly. Users can select a paper by its identifier, explore its connections with Breadth-First Search (BFS) or Depth-First Search (DFS) up to a chosen depth, and sort the results by year, title, or times referenced. RefScope also compares BFS and DFS between two papers by nodes visited, execution time, and maximum queue or stack size.

## How to run
1. Download [arxiv.zip](https://snap.stanford.edu/ogb/data/nodeproppred/arxiv.zip) and unzip it into a `data` folder so that it forms `data/arxiv`.
2. Decompress the `.gz` files inside `data/arxiv`.
3. Download [titleabs.tsv.gz](https://snap.stanford.edu/ogb/data/misc/ogbn_arxiv/titleabs.tsv.gz), decompress it, and place `titleabs.tsv` in `data/arxiv`. This file provides the paper titles used for display and alphabetical sorting.

```
g++ -std=c++17 -O2 -I. main.cpp menu/menu.cpp citation_graph/citation_graph.cpp 
traversal/traversal.cpp sorting/sorting.cpp -o refscope
```

4. Run:
```
./refscope
```

## Results
 
All tests were run on the full ogbn-arxiv dataset. Execution time is measured in milliseconds, and the maximum queue (BFS) or stack (DFS) size is the largest number of papers waiting to be explored at one time.
 
### Test 1: BFS and DFS performance comparison
 
Compares both algorithms between two papers, following references up to a depth of 5. Times were recorded over 3 runs.
 
| Setting | Value |
|---|---|
| Source paper ID | 25796 |
| Target paper ID | 53861 |
| Maximum depth | 5 |
| Citation direction | References |
 
<img src="assets/test1-console-output.png" alt="Test 1 console output" width="400" height="400">
 
| Run | BFS | DFS |
|---|---|---|
| 1 | 2.38 ms | 8.44 ms |
| 2 | 2.17 ms | 10.02 ms |
| 3 | 2.19 ms | 7.86 ms |
| **Average** | **2.25 ms** | **8.77 ms** |
 
| Metric | BFS | DFS |
|---|---|---|
| Nodes visited | 1,021 | 1,021 |
| Average execution time | 2.25 ms | 8.77 ms |
| Maximum queue / stack size | 427 | 47 |
| Target found | No | No |
 
| Average execution time | Maximum queue / stack size |
|---|---|
| ![Test 1 average execution time chart](assets/test1-execution-time-chart.png) | ![Test 1 maximum frontier size chart](assets/test1-frontier-size-chart.png) |
 
**Takeaways**
- BFS was about 3.9 times faster than DFS under these conditions.
- DFS's maximum stack size was 89% smaller than BFS's maximum queue size.
- Both algorithms visited the same number of unique papers, and neither found the target within the depth limit.
### Test 2: Target search
 
Checks that both algorithms stop as soon as the target paper is reached.
 
| Setting | Value |
|---|---|
| Source paper ID | 25796 |
| Target paper ID | 16023 |
| Maximum depth | 1 |
| Citation direction | References |
 
<img src="assets/test2-console-output.png" alt="Test 2 console output" width="400" height="400">
 
| Metric | BFS | DFS |
|---|---|---|
| Nodes visited | 2 | 2 |
| Execution time | 0.04 ms | 0.05 ms |
| Maximum queue / stack size | 7 | 7 |
| Target found | Yes | Yes |
 
### Test 3: Explore paper connections
 
Explores the connections of paper 25796 with different algorithms, citation directions and depths.
 
| Test | Algorithm | Direction | Max depth | Nodes visited | Connected papers | Execution time | Max queue / stack size |
|---|---|---|---|---|---|---|---|
| A | BFS | References | 1 | 8 | 7 | 0.04 ms | 7 |
| B | DFS | Cited by | 2 | 1 | 0 | 0.03 ms | 1 |
| C | BFS | Both | 2 | 2,519 | 2,518 | 1.89 ms | 2,511 |
| D | DFS | Both | 2 | 2,519 | 2,518 | 4.56 ms | 2,009 |
 
| Test A: BFS, references | Test B: DFS, cited by |
|---|---|
| ![Test 3A console output](assets/test3a-bfs-references.png) | ![Test 3B console output](assets/test3b-dfs-cited-by.png) |
 
| Test C: BFS, both directions | Test D: DFS, both directions |
|---|---|
| ![Test 3C console output](assets/test3c-bfs-both.png) | ![Test 3D console output](assets/test3d-dfs-both.png) |
 
**BFS vs DFS in both directions (Tests C and D)**
 
| Execution time | Maximum queue / stack size |
|---|---|
| ![Test 3 execution time chart](assets/test3-execution-time-chart.png) | ![Test 3 maximum frontier size chart](assets/test3-frontier-size-chart.png) |
 
**Takeaways**
- BFS was 2.41 times faster than DFS in this test.
- DFS's maximum stack size was 20% smaller than BFS's maximum queue size.
- Both algorithms discovered the same 2,518 connected papers.
- The application correctly handled a search with no connected papers (Test B).
### Test 4: Sorting
 
Sorts the results of a BFS search on paper 25756 (references, depth 1) in three different ways. All three sorts passed.
 
| Test | Sort by | Nodes visited | Connected papers | Execution time | Max queue size | Observed order | Result |
|---|---|---|---|---|---|---|---|
| A | Publication year | 9 | 8 | 0.13 ms | 8 | Oldest to newest | Passed |
| B | Title | 9 | 8 | 0.05 ms | 8 | Alphabetical (A-Z) | Passed |
| C | Citation count | 9 | 8 | 0.05 ms | 8 | Highest to lowest | Passed |
 
| Test A: by year | Test B: by title | Test C: by citation count |
|---|---|---|
| ![Test 4A sorted by year](assets/test4a-sort-year.png) | ![Test 4B sorted by title](assets/test4b-sort-title.png) | ![Test 4C sorted by citation count](assets/test4c-sort-citations.png) |