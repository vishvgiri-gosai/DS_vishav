#include <stdio.h>

// Call by Value
void swapValue(int a, int b)
{
    int temp;
    temp = a;
    a = b;
    b = temp;
}

// Call by Reference
void swapReference(int *a, int *b)
{
    int temp;
    temp = *a;
    *a = *b;
    *b = temp;
}

int main()
{
    int x = 10, y = 20;

    printf("Before Call by Value: x = %d, y = %d\n", x, y);
    swapValue(x, y);
    printf("After Call by Value: x = %d, y = %d\n", x, y);

    printf("\nBefore Call by Reference: x = %d, y = %d\n", x, y);
    swapReference(&x, &y);
    printf("After Call by Reference: x = %d, y = %d\n", x, y);

    return 0;
}
