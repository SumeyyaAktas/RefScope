<div align="center">

  # RefScope

 </div>

<div align="center">
</div>

RefScope is a console application that explores the citation network of the [ogbn-arxiv](https://ogb.stanford.edu/docs/nodeprop/#ogbn-arxiv) dataset (about 169,343 papers and 1,166,243 citations). It finds papers connected through citations using Breadth-First Search (BFS) and Depth-First Search (DFS), and compares the two algorithms by nodes visited, execution time, and maximum queue or stack size.

## How to run
1. Download [arxiv.zip](https://snap.stanford.edu/ogb/data/nodeproppred/arxiv.zip) and unzip it into a `data` folder so that it forms `data/arxiv`.
2. Decompress the `.gz` files inside `data/arxiv`.
3. Download [titleabs.tsv.gz](https://snap.stanford.edu/ogb/data/misc/ogbn_arxiv/titleabs.tsv.gz), decompress it, and place `titleabs.tsv` in `data/arxiv`. This file provides the paper titles used for display and alphabetical sorting.