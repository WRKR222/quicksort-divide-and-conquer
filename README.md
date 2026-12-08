# Quicksort: Divide and Conquer

**Unit:** ICS 2301 Design and Analysis of Algorithms

**Input:** `A = [10, 15, 20, 30, 40]`, pivot = first element (10)

## 1. Divide and Conquer strategy

| Step | What Quicksort does |
|------|---------------------|
| **Divide** | `partition()` picks the pivot (`A[low]`), moves smaller elements left and larger ones right, then puts the pivot in its final position `p`. |
| **Conquer** | Recursively quicksort `A[low..p-1]` and `A[p+1..high]`. |
| **Combine** | Nothing to do. The sub-arrays are sorted in place, so the whole array ends up sorted. |

## 2. Algorithm (pseudocode)

```
QUICKSORT(A, low, high)
    if low < high
        p = PARTITION(A, low, high)       // Divide
        QUICKSORT(A, low, p - 1)          // Conquer left
        QUICKSORT(A, p + 1, high)         // Conquer right

PARTITION(A, low, high)
    pivot = A[low]
    i = low
    for j = low + 1 to high
        if A[j] < pivot
            i = i + 1
            swap A[i], A[j]
    swap A[low], A[i]
    return i
```

## 3. Trace on [10, 15, 20, 30, 40]

| Level | Sub-array | Pivot | Comparisons | Left | Right |
|-------|-----------|-------|-------------|------|-------|
| 0 | [10, 15, 20, 30, 40] | 10 | 4 | [] | [15, 20, 30, 40] |
| 1 | [15, 20, 30, 40] | 15 | 3 | [] | [20, 30, 40] |
| 2 | [20, 30, 40] | 20 | 2 | [] | [30, 40] |
| 3 | [30, 40] | 30 | 1 | [] | [40] |
| 4 | [40] | none (base case) | 0 | none | none |

```
            [10,15,20,30,40]   p=10
           /                \
         []            [15,20,30,40]   p=15
                      /            \
                    []          [20,30,40]   p=20
                               /         \
                             []        [30,40]   p=30
                                      /       \
                                    []        [40]
```

**Total comparisons** = 4 + 3 + 2 + 1 = **10** = n(n−1)/2. **Swaps** = 0.
The array is already sorted, so every pivot is the smallest element. Each split is
as unbalanced as it can be: 0 elements on the left and n−1 on the right.

## 4. Time complexity

**This input (worst case):** each call removes only the pivot.

```
T(n) = T(n−1) + (n−1),  T(1) = 0
     = (n−1) + (n−2) + ... + 1
     = n(n−1)/2
     = O(n²)
```
For n = 5: 5·4/2 = 10 comparisons, which matches the program's count.

**Best case** (pivot always splits the array in half):
`T(n) = 2T(n/2) + (n−1)`, which gives **O(n log n)** by the Master Theorem (a = 2, b = 2, f(n) = Θ(n)).

**Average case:** **O(n log n)**, about 1.39·n·log₂n comparisons.

| Case | Time |
|------|------|
| Best | O(n log n) |
| Average | O(n log n) |
| Worst (this input) | **O(n²)** |

## 5. Space complexity

Quicksort sorts in place, so the extra space comes only from the recursion stack.

* **This input (worst case):** recursion depth = n (levels 0–4, so 5 stack frames). Space is **O(n)**.
* **Best/average case:** depth is about log n. Space is **O(log n)**.

## 6. Run it

```bash
gcc -Wall -o qs quicksort_divide_and_conquer.c
./qs
```

The program prints the recursion trace, comparison count (10), swap count (0) and maximum recursion depth (4).

## 7. Conclusion

When the first element is the pivot, already-sorted input like `[10, 15, 20, 30, 40]` is
Quicksort's **worst case: O(n²) time and O(n) space**. Choosing a random pivot or the
median of three avoids this and gives the expected O(n log n) time.
