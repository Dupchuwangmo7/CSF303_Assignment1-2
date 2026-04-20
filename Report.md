# Data Structures & Algorithms - Assignments 1 & 2

## ASSIGNMENT 1 

## Question 1: STL Usage in C++ 

### Part (a) - Vector: Reverse Output

A `vector` stores N integers dynamically. The STL `reverse()` function reverses the elements in-place using iterators.

![alt text](screenshots/A1_Q1_fig1.png)

**How it works:**
- vector<int> v(n) allocates a dynamic array of size N.
- reverse(v.begin(), v.end()) reverses elements in-place — O(N).
- A range-based for loop prints the reversed elements.
- **Time:** O(N) 
- **Space:** O(N)


### Part (b) - Deque: Push/Pop Operations

A `deque` supports O(1) insertion and deletion at both ends, unlike a vector.

![alt text](screenshots/A1_Q1_fig2.png)

**Operations trace:**

| Step | Operation | Deque State |
|------|-----------|-------------|
| 1 | push_back(10) | [10] |
| 2 | push_back(20) | [10, 20] |
| 3 | push_front(5) | [5, 10, 20] |
| 4 | push_back(30) | [5, 10, 20, 30] |
| 5 | pop_front() | [10, 20, 30] |
| 6 | push_front(1) | [1, 10, 20, 30] |
| 7 | pop_front() | **[10, 20, 30]** ← final |



### Part (c) - std::array: Sum with accumulate

`std::array` is a fixed-size container stored on the stack. `accumulate()` from `<numeric>` computes the sum.


![alt text](screenshots/A1_Q1_fig3.png)


**Key points:**
- Size is fixed at compile time — no heap allocation.
- accumulate(begin, end, initial_value) sums all elements.
- **Time Complexity:** O(N) 
- **Space Compkexity:** O(1) extra



## Question 2: Bellman-Ford Algorithm

The Bellman-Ford algorithm finds shortest paths from a single source vertex, even with negative edge weights. It also detects negative weight cycles.

### Algorithm Steps

1. **Initialize:** Set `dist[src] = 0`, all others = ∞.
2. **Relax** all edges V−1 times: if `dist[u] + w < dist[v]`, update `dist[v]`.
3. **Detect negative cycle:** Do one more relaxation pass. If any edge still relaxes, a negative cycle exists.

![alt text](screenshots/A1_Q2_fig.png)

### Sample Run

![alt text](screenshots/A1_Q2_solution.png)

### Complexity
Time Complexity : O(V*E) where V is vertices and E is edges.

Space Complexity: O(V)

## Question 3: Floyd-Warshall Algorithm

Floyd-Warshall computes **all-pairs shortest paths** by progressively trying every vertex as an intermediate stop.

### Algorithm

For each intermediate vertex `k`, for every pair `(i, j)`:
```
dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])
```

![alt text](screenshots/A1_Q3_fig1.png)

### Negative Cycle Detection

After the algorithm, check `dist[i][i] < 0`. A negative self-distance means vertex `i` lies on a negative-weight cycle.

### Example Distance Matrix

![alt text](screenshots/A1_Q3_solution.png)

For graph: `0→1(3), 1→2(1), 2→3(2), 0→3(10)`

```
       V0    V1    V2    V3
V0  [   0     3     4     6  ]
V1  [ INF     0     1     3  ]
V2  [ INF   INF     0     2  ]
V3  [ INF   INF   INF     0  ]
```

### Theoretical Explanation

**Why it works with negative edge weights:**
Floyd-Warshall only adds edge weights together and picks the minimum. Negative weights are just smaller numbers — the `min()` comparison handles them correctly, and no assumption of positive weights is made anywhere in the algorithm.

**Why it fails with negative cycles:**
A negative cycle lets you keep reducing the path length by looping around it indefinitely, making the true shortest path negative infinity. Floyd-Warshall cannot converge to a finite answer. We detect this after the fact by checking `dist[i][i] < 0` — a vertex that can reach itself with a negative total weight is on a negative cycle.

### Complexity

Time Complexity = O(V³) 


Space Complexity =  O(V²) 


## ASSIGNMENT 2 

## Question 1: Bitmasking 

Bitmasking uses the binary representation of integers to efficiently enumerate all subsets of a set.

### Core Idea

For N elements, there are **2^N subsets**. Each subset maps to a bitmask (0 to 2^N − 1). If bit `i` is set in the mask, `arr[i]` is included.


### Part (a) - Generating All Subsets

![alt text](screenshots/A2_Q1_fig1.png)

- Loop `mask` from `0` to `(1 << N) - 1`.
- For each mask, check every bit: `if (mask & (1 << i))` → include `arr[i]`.
- `mask = 0` represents the empty set.

### Part (b) - Count Subsets Divisible by K

![alt text](screenshots/A2_Q1_fig2.png)

After computing each subset's sum, check `sum % K == 0`.

**Example:** Set = {1, 2, 3}, K = 3

```
mask=000 → {}      sum=0   (0 % 3 = 0)
mask=001 → {1}     sum=1
mask=010 → {2}     sum=2
mask=011 → {1,2}   sum=3  
mask=100 → {3}     sum=3  
mask=101 → {1,3}   sum=4
mask=110 → {2,3}   sum=5
mask=111 → {1,2,3} sum=6  

Count = 4
```

**Complexity:** O(2^N × N) - feasible for N ≤ 20.



## Question 2: Johnson's Algorithm 

### Part (a) - Why Johnson's is More Efficient than Floyd-Warshall for Sparse Graphs

Floyd-Warshall always runs in **O(V³)** regardless of the number of edges. For sparse graphs where E << V², most of that work is wasted.

Johnson's Algorithm instead uses:
- **Bellman-Ford once:** O(V × E) for reweighting
- **Dijkstra from every vertex:** O(V × (E + V) log V) with a priority queue

For sparse graphs (E ≈ V), the total is **O(V² log V + VE)**, which is significantly faster than O(V³).

### Part (b) - Edge Reweighting Using Bellman-Ford

Dijkstra requires non-negative edge weights. Johnson's solves this with reweighting:

1. Add a virtual source vertex `s`, connected to every vertex with weight 0.
2. Run **Bellman-Ford** from `s` to compute shortest distances `h[v]` for all v.
3. Reweight every edge `(u → v, w)` as:

```
w'(u, v) = w + h[u] − h[v]
```

4. All reweighted edges are guaranteed non-negative (by the triangle inequality).
5. Run **Dijkstra** from each vertex on the reweighted graph.
6. Recover original distances: `dist(u, v) = d'(u, v) − h[u] + h[v]`



## Question 3: Arbitrage Detection in Currency Exchange 

### Part (a) - Modelling as a Weighted Directed Graph

- Each **currency** (USD, EUR, GBP, etc.) is a **vertex**.
- Each **exchange rate** r(A → B) is a **directed edge** from A to B with weight r.
- Arbitrage occurs when a cycle A → B → C → A produces a **product of rates > 1** (more money returns than started).

### Part (b) - Logarithmic Transformation

Detect when `r1 × r2 × r3 × ... > 1`. Taking the negative logarithm:

```
product > 1
⟺  log(r1) + log(r2) + ... > 0
⟺  −log(r1) − log(r2) − ... < 0
```

So assign each edge weight: `w(u → v) = −log(exchange_rate(u, v))`

This converts arbitrage detection into finding a **negative-weight cycle** in the transformed graph.

### Part (c) - Algorithm Used: Bellman-Ford

**Why Bellman-Ford?**
- The log-transformed weights may be negative — Dijkstra cannot handle this.
- Bellman-Ford's V-th relaxation step directly detects negative-weight cycles.
- A negative cycle found = an arbitrage opportunity exists.



## Question 4: Edmonds' Algorithm 

### Problem Statement

Edmonds' Algorithm (also called the **Chu-Liu/Edmonds' algorithm**) solves the **Minimum Spanning Arborescence** problem:

Given a weighted directed graph G = (V, E, w) and a designated root vertex r, find a minimum-weight directed spanning tree rooted at r — where every vertex v ≠ r has exactly one directed path from r, and the total edge weight is minimized.

### Key Points

- It is the **directed equivalent** of Prim's/Kruskal's algorithm (which apply to undirected graphs).
- For each non-root vertex, the minimum-weight incoming edge is selected first.
- If the selected edges form a **cycle**, it is contracted into a single super-vertex and the algorithm recurses.
- **Time complexity:** O(E × V), or O(E log V) with Fibonacci heaps.
- **Applications:** Network routing, dependency resolution, optimizing directed infrastructure.


## Question 5: String Matching Algorithms 

### Part (a) - KMP: LPS Array for "ABABCABAB"

The **Longest Prefix Suffix (LPS)** array records, for each index `i`, the length of the longest proper prefix of `pattern[0..i]` that is also a suffix.


![alt text](<screenshots/ A2_Q5_fig1.png>)

#### LPS Table for "ABABCABAB"

| Index | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 |
|-------|---|---|---|---|---|---|---|---|---|
| Char  | A | B | A | B | C | A | B | A | B |
| LPS   | 0 | 0 | 1 | 2 | 0 | 1 | 2 | 3 | 4 |

#### Step-by-Step Explanation

| i | Char | LPS[i] | Reason |
|---|------|--------|--------|
| 0 | A | 0 | Single character — no proper prefix |
| 1 | B | 0 | prefix "A" ≠ suffix "B" |
| 2 | A | 1 | prefix "A" = suffix "A" |
| 3 | B | 2 | prefix "AB" = suffix "AB" |
| 4 | C | 0 | "C" breaks all matches |
| 5 | A | 1 | prefix "A" = suffix "A" |
| 6 | B | 2 | prefix "AB" = suffix "AB" |
| 7 | A | 3 | prefix "ABA" = suffix "ABA" |
| 8 | B | 4 | prefix "ABAB" = suffix "ABAB" |


### Part (b) - Rabin-Karp: Hash Collisions & Complexity

#### Handling Hash Collisions

Rabin-Karp computes a rolling hash of each text window and compares it to the pattern's hash. A hash match does **not** guarantee a true match — this is called a **spurious hit (false positive)**.

When a hash match occurs, Rabin-Karp performs a **character-by-character verification**. If they don't match, it was a collision and the algorithm continues. Using a large prime as the modulus keeps collision probability very low.

#### Time Complexity

| Case | Complexity | When it occurs |
|------|-----------|----------------|
| Average | O(N + M) | Few or no hash collisions |
| Worst | O(N × M) | All windows collide (e.g., all same characters), triggering verification every time |

N = length of text, M = length of pattern.


