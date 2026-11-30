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