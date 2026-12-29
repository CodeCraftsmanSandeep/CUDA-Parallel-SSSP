# CUDA Parallel SSSP
# CPU variants build with g++. GPU variants require nvcc.

CXX      ?= g++
NVCC     ?= nvcc
CXXFLAGS ?= -O3 -std=c++17 -Iinclude
NVCCFLAGS?= -O3 -std=c++17 -Iinclude

COMMON_CPP := src/common/timer.cpp src/common/stats.cpp
STATIC_MAIN := src/static/main.cpp
DYNAMIC_MAIN := src/dynamic/main.cpp

CPU_BINS := \
	bin/static_cpu_bellman_ford \
	bin/static_cpu_bellman_ford_frontier \
	bin/static_cpu_bellman_ford_frontier_csr

GPU_BINS := \
	bin/static_gpu_edge_parallel \
	bin/static_gpu_frontier_edge_parallel \
	bin/static_gpu_csr_vertex_parallel \
	bin/static_gpu_csr_warp_parallel \
	bin/static_gpu_csr_block_parallel \
	bin/dynamic_gpu_sssp

.PHONY: all cpu gpu clean test

all: cpu
	@if command -v $(NVCC) >/dev/null 2>&1; then \
		$(MAKE) gpu; \
	else \
		echo "nvcc not found; built CPU targets only."; \
	fi

cpu: $(CPU_BINS)

gpu: $(GPU_BINS)

bin:
	mkdir -p bin

bin/static_cpu_bellman_ford: bin $(COMMON_CPP) $(STATIC_MAIN) src/static/cpu/bellman_ford.cpp
	$(CXX) $(CXXFLAGS) -o $@ $(COMMON_CPP) $(STATIC_MAIN) src/static/cpu/bellman_ford.cpp

bin/static_cpu_bellman_ford_frontier: bin $(COMMON_CPP) $(STATIC_MAIN) src/static/cpu/bellman_ford_frontier.cpp
	$(CXX) $(CXXFLAGS) -o $@ $(COMMON_CPP) $(STATIC_MAIN) src/static/cpu/bellman_ford_frontier.cpp

bin/static_cpu_bellman_ford_frontier_csr: bin $(COMMON_CPP) $(STATIC_MAIN) src/static/cpu/bellman_ford_frontier_csr.cpp
	$(CXX) $(CXXFLAGS) -o $@ $(COMMON_CPP) $(STATIC_MAIN) src/static/cpu/bellman_ford_frontier_csr.cpp

bin/static_gpu_edge_parallel: bin $(COMMON_CPP) $(STATIC_MAIN) src/static/gpu/edge_parallel.cu
	$(NVCC) $(NVCCFLAGS) -o $@ $(COMMON_CPP) $(STATIC_MAIN) src/static/gpu/edge_parallel.cu

bin/static_gpu_frontier_edge_parallel: bin $(COMMON_CPP) $(STATIC_MAIN) src/static/gpu/frontier_edge_parallel.cu
	$(NVCC) $(NVCCFLAGS) -o $@ $(COMMON_CPP) $(STATIC_MAIN) src/static/gpu/frontier_edge_parallel.cu

bin/static_gpu_csr_vertex_parallel: bin $(COMMON_CPP) $(STATIC_MAIN) src/static/gpu/csr_vertex_parallel.cu
	$(NVCC) $(NVCCFLAGS) -o $@ $(COMMON_CPP) $(STATIC_MAIN) src/static/gpu/csr_vertex_parallel.cu

bin/static_gpu_csr_warp_parallel: bin $(COMMON_CPP) $(STATIC_MAIN) src/static/gpu/csr_warp_parallel.cu
	$(NVCC) $(NVCCFLAGS) -o $@ $(COMMON_CPP) $(STATIC_MAIN) src/static/gpu/csr_warp_parallel.cu

bin/static_gpu_csr_block_parallel: bin $(COMMON_CPP) $(STATIC_MAIN) src/static/gpu/csr_block_parallel.cu
	$(NVCC) $(NVCCFLAGS) -o $@ $(COMMON_CPP) $(STATIC_MAIN) src/static/gpu/csr_block_parallel.cu

bin/dynamic_gpu_sssp: bin src/common/timer.cpp $(DYNAMIC_MAIN) src/dynamic/dynamic_sssp.cu
	$(NVCC) $(NVCCFLAGS) -o $@ src/common/timer.cpp $(DYNAMIC_MAIN) src/dynamic/dynamic_sssp.cu

test: cpu
	@echo "== bellman_ford =="
	./bin/static_cpu_bellman_ford < examples/static_sample.txt
	@echo "== bellman_ford_frontier =="
	./bin/static_cpu_bellman_ford_frontier < examples/static_sample.txt
	@echo "== bellman_ford_frontier_csr =="
	./bin/static_cpu_bellman_ford_frontier_csr < examples/static_sample.txt
	@echo "== negative cycle =="
	./bin/static_cpu_bellman_ford < examples/static_negative_cycle.txt

clean:
	rm -rf bin
