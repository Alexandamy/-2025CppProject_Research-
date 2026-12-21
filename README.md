# -C++ Project Research-
Designing the Cache in a MIPS Five-Stage Pipeline SimulatorPersonal ；codes for C++ programming practice. C++ internship practice, covering OOP, STL and debugging. My C++ lab notes with sample implementations. C++ programming exercise repository, OOP and STL focused.
It also implements a binomial heap. A binomial heap is a collection of binomial trees, and a binomial tree is an ordered tree defined recursively. Its recursive definition is as follows:
(1) The binomial tree B₀ has only one node;
(2) The binomial tree Bₖ consists of two binomial trees B(k−1), where one tree is the leftmost child of the root of the other.
Figure (a) The recursively defined binomial tree Bₖ; triangles denote rooted subtrees.
Figure (b) Binomial trees B₀ through B₄.
Figure (c) An alternative view of the binomial tree Bₖ.
Binomial trees have the following properties:
1. The tree Bₖ contains 2ᵏ nodes;
2. The height of the tree is k;
3. There are C(i, k) nodes at depth i, where i = 0, 1, 2, ..., k.
A binomial heap H is a collection of binomial trees satisfying these properties:
1. Every binomial tree in H obeys the min-heap property;
2. For any integer k, H contains at most one binomial tree whose root has degree k.
