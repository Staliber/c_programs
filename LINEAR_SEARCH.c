#include <stdio.h>
int main() {
    int arr[50], n, key, i, found = 0;
    // Input size of array
    printf("Enter number of elements: ");
    scanf("%d", &n);
    // Input array elements
    printf("Enter %d elements:\n", n);
    for (i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }
    // Input element to search
    printf("Enter element to search: ");
    scanf("%d", &key);
    // Linear search (0-based index output)
    for (i = 0; i < n; i++) {
        if (arr[i] == key) {
            printf("Element %d found at index %d.\n", key, i);
            found = 1;
            break;
        }
    }
    if (!found) {
        printf("Element %d not found in the array.\n", key);
    }
    return 0;
}