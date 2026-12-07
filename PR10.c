#include <stdio.h>

#define SIZE 10

int main()
{
    int hashTable[SIZE];
    int n, i, key, index, j;

    for (i = 0; i < SIZE; i++)
        hashTable[i] = -1;

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");

    for (i = 0; i < n; i++)
    {
        scanf("%d", &key);

        index = key % SIZE;

        for (j = 0; j < SIZE; j++)
        {
            if (hashTable[index] == -1)
            {
                hashTable[index] = key;
                break;
            }

            index = (index + 1) % SIZE;
        }

        if (j == SIZE)
            printf("Hash Table is full. Cannot insert %d\n", key);
    }

    printf("\nHash Table:\n");
    printf("Index\tValue\n");

    for (i = 0; i < SIZE; i++)
    {
        printf("%d\t%d\n", i, hashTable[i]);
    }

    return 0;
}
