/*
 * Quicksort - Divide and Conquer demonstration
 * Array: {10, 15, 20, 30, 40}, pivot = first element of each sub-array (10 first)
 *
 * DIVIDE  : partition() places the pivot in its final position,
 *           smaller elements to its left, larger to its right.
 * CONQUER : quickSort() recursively sorts the left and right sub-arrays.
 * COMBINE : nothing to do - the sub-arrays are sorted in place.
 */
#include <stdio.h>

static int comparisons = 0;   /* key comparisons made          */
static int swaps = 0;         /* element swaps made            */
static int maxDepth = 0;      /* deepest recursion level seen  */

void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
    swaps++;
}

void printRange(int arr[], int low, int high) {
    int i;
    printf("[");
    for (i = low; i <= high; i++) {
        printf("%d%s", arr[i], i < high ? ", " : "");
    }
    printf("]");
}

void indent(int depth) {
    int i;
    for (i = 0; i < depth; i++) printf("    ");
}

/* DIVIDE: pivot = arr[low]; returns pivot's final index */
int partition(int arr[], int low, int high) {
    int pivot = arr[low];
    int i = low, j;

    for (j = low + 1; j <= high; j++) {
        comparisons++;
        if (arr[j] < pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    if (i != low) swap(&arr[low], &arr[i]);
    return i;
}

void quickSort(int arr[], int low, int high, int depth) {
    int p;

    if (depth > maxDepth) maxDepth = depth;

    indent(depth);
    printf("Level %d: quickSort", depth);
    printRange(arr, low, high);

    if (low >= high) {                       /* base case: 0 or 1 element */
        printf("  -> base case (already sorted)\n");
        return;
    }

    p = partition(arr, low, high);           /* DIVIDE */
    printf("  pivot=%d -> left=", arr[p]);
    if (p - 1 >= low) printRange(arr, low, p - 1); else printf("[]");
    printf(" right=");
    if (p + 1 <= high) printRange(arr, p + 1, high); else printf("[]");
    printf("\n");

    if (p - 1 >= low)  quickSort(arr, low, p - 1, depth + 1);   /* CONQUER left  */
    if (p + 1 <= high) quickSort(arr, p + 1, high, depth + 1);  /* CONQUER right */
}

int main(void) {
    int arr[] = {10, 15, 20, 30, 40};
    int n = sizeof(arr) / sizeof(arr[0]);
    int i;

    printf("Original array: ");
    printRange(arr, 0, n - 1);
    printf("\n\nRecursion trace (pivot = first element):\n");

    quickSort(arr, 0, n - 1, 0);

    printf("\nSorted array:   ");
    printRange(arr, 0, n - 1);
    printf("\n\nKey comparisons     : %d  (n(n-1)/2 = %d)\n", comparisons, n * (n - 1) / 2);
    printf("Swaps               : %d\n", swaps);
    printf("Max recursion depth : %d  (stack frames = %d = n)\n", maxDepth, maxDepth + 1);

    printf("\nTime complexity : O(n^2) here - worst case (sorted input, first-element pivot)\n");
    printf("                  O(n log n) best/average case\n");
    printf("Space complexity: O(n) here - recursion depth n; O(log n) best/average\n");

    for (i = 1; i < n; i++) {               /* self-check */
        if (arr[i - 1] > arr[i]) { printf("ERROR: not sorted\n"); return 1; }
    }
    return 0;
}
