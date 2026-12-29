<h1 align="center">CUDA Parallel SSSP</h1>

<p align="center">
  <b>Single-Source Shortest Path on directed weighted graphs, with CPU baselines and CUDA kernels for static and dynamic workloads.</b>
</p>

<p align="center">
  <img alt="CUDA" src="https://img.shields.io/badge/CUDA-Parallel%20SSSP-76B900?style=for-the-badge">
  <img alt="C++" src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge">
  <img alt="Algorithm" src="https://img.shields.io/badge/Algorithm-Bellman--Ford-F7B500?style=for-the-badge">
  <img alt="License" src="https://img.shields.io/badge/License-MIT-2EA44F?style=for-the-badge">
</p>

<p align="center">
  Static graphs &nbsp;·&nbsp; Dynamic edge inserts &nbsp;·&nbsp; Negative-cycle detection &nbsp;·&nbsp; CPU and GPU variants
</p>

---

## About

This repository implements **Single-Source Shortest Path (SSSP)** for directed graphs that may contain negative edge weights. Every solver reports the distance from one source vertex, or detects a negative cycle reachable from that source.

The static solvers consume a complete edge list. The dynamic solver starts from an empty graph, accepts batched edge insertions, and answers distance queries after the graph changes. CPU code provides sequential Bellman-Ford baselines. GPU code maps the same relaxations onto CUDA threads, warps, and blocks.

---

## Design

### Static pipeline

```mermaid
flowchart LR
    IN["Edge list<br/>n m<br/>u v w<br/>source"] --> HOST["Host driver"]
    HOST --> CPU["CPU Bellman-Ford<br/>edge list / frontier / CSR"]
    HOST --> GPU["CUDA kernels<br/>edge / frontier / CSR"]
    CPU --> OUT["CSV timings<br/>distances or negative cycle"]
    GPU --> OUT
```

Each static binary runs the selected solver 11 times, then prints mean, median, and standard deviation in milliseconds, followed by either a negative-cycle message or `Vertex,Distance` rows. Unreachable vertices print `INF`.

### Relaxation loop

```mermaid
flowchart TD
    INIT["dist[source] = 0<br/>dist[v] = INF"] --> RELAX["Relax outgoing edges"]
    RELAX --> CHANGED{"Any distance improved?"}
    CHANGED -->|yes, and iterations < |V|| RELAX
    CHANGED -->|no| DONE["Write distances"]
    CHANGED -->|yes after |V| iterations| NEG["Negative cycle detected"]
```

Frontier variants keep two flag arrays. Only vertices whose distance changed in the previous round are allowed to relax outgoing edges. CSR variants store the graph as `rowPtr`, `colInd`, and `weights` so a vertex can walk its adjacency list without scanning the full edge list.

### Dynamic pipeline

```mermaid
flowchart LR
    START["Empty graph<br/>n, source"] --> Q{"Query"}
    Q -->|"+ k edges"| INS["Sort batch<br/>insert into adjacency lists<br/>repair distances"]
    Q -->|"? vertices"| ASK["Print requested distances"]
    INS --> Q
    ASK --> Q
```

A `+` query inserts `k` edges and updates SSSP only if a newly inserted edge improves a distance. A `?` query prints distances for a vertex list, or for every vertex when the count is `-1`.

---

## Implementations

| Binary | Device | Graph layout | Idea |
|---|---|---|---|
| `static_cpu_bellman_ford` | CPU | Edge list | Classic Bellman-Ford |
| `static_cpu_bellman_ford_frontier` | CPU | Edge list | Frontier flags skip inactive vertices |
| `static_cpu_bellman_ford_frontier_csr` | CPU | Adjacency list | Frontier queues over CSR-style lists |
| `static_gpu_edge_parallel` | GPU | Edge SoA | One thread per edge |
| `static_gpu_frontier_edge_parallel` | GPU | Edge SoA | Edge-parallel frontier flags |
| `static_gpu_csr_vertex_parallel` | GPU | CSR | One thread per vertex |
| `static_gpu_csr_warp_parallel` | GPU | CSR | One warp per vertex |
| `static_gpu_csr_block_parallel` | GPU | CSR | One block per vertex |
| `dynamic_gpu_sssp` | GPU | Dynamic adjacency lists | Batched inserts and queries |

---

## Input formats

### Static graph

```text
n m
u v w
...
source
```

`examples/static_sample.txt`:

```text
5 6
0 1 4
0 2 2
1 2 1
1 3 5
2 3 8
2 4 10
0
```

Expected distances: `0:0`, `1:4`, `2:2`, `3:9`, `4:12`.

### Dynamic graph

```text
n
source
q
+ k
u v w
...
? t
v1 v2 ...
? -1
```

See `examples/dynamic_sample.txt`.

---

## Build and run

CPU variants need a C++17 compiler. GPU variants need the NVIDIA CUDA toolkit and `nvcc`.

```bash
git clone https://github.com/CodeCraftsmanSandeep/CUDA-Parallel-SSSP.git
cd CUDA-Parallel-SSSP

make cpu
make test
```

Build every target that the machine can compile:

```bash
make
```

Run one static solver:

```bash
./bin/static_cpu_bellman_ford < examples/static_sample.txt
./bin/static_gpu_csr_warp_parallel < examples/static_sample.txt
```

Run the dynamic solver:

```bash
./bin/dynamic_gpu_sssp < examples/dynamic_sample.txt
```

`make test` checks the three CPU solvers on the sample DAG and confirms negative-cycle detection.

---

## Repository layout

```text
.
├── include/sssp/                 # Shared types, timer, stats, CUDA checks
├── src/
│   ├── common/                   # Timer and benchmark statistics
│   ├── static/
│   │   ├── main.cpp              # Static graph driver
│   │   ├── cpu/                  # Sequential Bellman-Ford variants
│   │   └── gpu/                  # CUDA static kernels
│   └── dynamic/                  # Dynamic insert/query solver
├── examples/                     # Sample static and dynamic inputs
├── Makefile
├── LICENSE
└── README.md
```

---

## Results format

Static solvers print:

```text
Num-runs,Mean-time(ms),Median-time(ms),Std-deviation(ms)
11,...
Vertex,Distance
0,0
1,4
```

If a reachable negative cycle exists, the solver prints `Negative Cycle Detected!` instead of the distance table.

---

## License

Source code in this repository is released under the [MIT License](LICENSE).
