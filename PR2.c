#include <stdio.h>
#define MAX 5

int stack[MAX];
int top = -1;

void push()
{
    int item;

    if(top == MAX - 1)
        printf("Stack Overflow\n");
    else
    {
        printf("Enter element: ");
        scanf("%d", &item);
        top++;
        stack[top] = item;
        printf("Element pushed successfully\n");
    }
}

void pop()
{
    if(top == -1)
        printf("Stack Underflow\n");
    else
    {
        printf("Deleted element: %d\n", stack[top]);
        top--;
    }
}

void peep()
{
    int pos;

    printf("Enter position: ");
    scanf("%d", &pos);

    if(pos < 1 || pos > top + 1)
        printf("Invalid Position\n");
    else
        printf("Element: %d\n", stack[top - pos + 1]);
}

void change()
{
    int pos, item;

    printf("Enter position: ");
    scanf("%d", &pos);

    if(pos < 1 || pos > top + 1)
        printf("Invalid Position\n");
    else
    {
        printf("Enter new element: ");
        scanf("%d", &item);
        stack[top - pos + 1] = item;
        printf("Element changed successfully\n");
    }
}

void display()
{
    int i;

    if(top == -1)
        printf("Stack is Empty\n");
    else
    {
        printf("Stack elements are:\n");
        for(i = top; i >= 0; i--)
            printf("%d\n", stack[i]);
    }
}

int main()
{
    int choice;

    while(1)
    {
        printf("\n1. PUSH");
        printf("\n2. POP");
        printf("\n3. PEEP");
        printf("\n4. CHANGE");
        printf("\n5. DISPLAY");
        printf("\n6. EXIT");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: push(); break;
            case 2: pop(); break;
            case 3: peep(); break;
            case 4: change(); break;
            case 5: display(); break;
            case 6: return 0;
            default: printf("Invalid Choice\n");
        }
    }

    return 0;
}
