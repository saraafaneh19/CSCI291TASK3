// ITERATIVE FUNCTION 
// rearranges the array so that odd numbers go to the front and even numbers go to the back using a loop.
void rearrangeIterative(int A[], int n, int result[]) {

    // index for placing odd numbers from the front
    int left = 0;

    // index for placing even numbers from the back
    int right = n - 1;

    // loops through all elements in the original array
    for (int i = 0; i < n; i++) {

        // if the number is odd
        if (A[i] % 2 != 0) {       
            result[left] = A[i];  // place number at the front
            left++;               // move front index
        } 
        // if the number is even
        else {                    
            result[right] = A[i]; // place number atthe  back
            right--;              // move back index
        }
    }
}

// RECURSIVE FUNCTION 
// rearranges the array using recursion instead of a loop.
void rearrangeRecursive(int A[], int result[], int i, int left, int right, int n) {

    // base case, stop recursion when all elements are scanned
    if (i == n) {
        return;
    }

    // if the current element is odd, place it at the front
    if (A[i] % 2 != 0) {          
        result[left] = A[i];
        rearrangeRecursive(A, result, i + 1, left + 1, right, n);
    } 
    // if the current element is even, place it at the back
    else {                      
        result[right] = A[i];
        rearrangeRecursive(A, result, i + 1, left, right - 1, n);
    }
}

// RECURSION STARTER FUNCTION 
// this function initializes the first recursive call
void startRecursive(int A[], int n, int result[]) {
    rearrangeRecursive(A, result, 0, 0, n - 1, n);
}


#include <stdio.h>

//FUNCTION PROTOTYPES 

void rearrangeIterative(int A[], int n, int result[]);
void rearrangeRecursive(int A[], int result[], int i, int left, int right, int n);
void startRecursive(int A[], int n, int result[]);

// MAIN FUNCCTION
int main() {

    // original array
    int A[] = {3, 8, 5, 2, 7, 10, 1};

    // calculates number of elements in the array
    int n = sizeof(A) / sizeof(A[0]);

    // result arrays for both versions
    int iterativeResult[20];
    int recursiveResult[20];

    // testing iterative array
    rearrangeIterative(A, n, iterativeResult);

    printf("Iterative result: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", iterativeResult[i]);
    }
    printf("\n");

    //testing recursive array
    startRecursive(A, n, recursiveResult);

    printf("Recursive result: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", recursiveResult[i]);
    }
    printf("\n");

    return 0;  
}
