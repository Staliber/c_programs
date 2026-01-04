#include <stdio.h>
// Function to sort the array (simple Bubble Sort)
void sortArray(int arr[], int n) 
{
    for (int i = 0; i < n - 1; i++) 
    {
        for (int j = 0; j < n - 1 - i; j++) 
        {
            if (arr[j] > arr[j + 1]) 
            {
                // Swap elements
                int temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}
// Binary Search Function
int binarySearch(int arr[], int n, int target) {
    int low = 0, high = n - 1;
        while (low <= high) 
        {
        int mid = (low + high) / 2;

        if (arr[mid] == target)
        { 
            return mid;  // Element found 
        }    
        else if(arr[mid] < target)
        {
          low = mid + 1;
        } 
        else{
            high = mid - 1;
            }
}
    return -1;  // Element not found
}
int main() {
    int n, target;
    printf("Enter the number of elements: ");
    scanf("%d", &n);
    int arr[n];
    printf("Enter %d elements:\n", n);
    for (int i = 0; i < n; i++)
        scanf("%d", &arr[i]);
    // Sort the array before binary search
    sortArray(arr, n);
    printf("Enter the element to search: ");
    scanf("%d", &target);
    int result = binarySearch(arr, n, target);\
    if (result != -1)
    {
     printf("Element %d found at index %d (sorted array).\n", target, result);
    }  
    else
    {
     printf("Element %d not found in the array.\n", target);
    }
    return 0;
}
