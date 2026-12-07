#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *top = NULL;

void push()
{
    struct node *newnode;
    int value;

    newnode = (struct node *)malloc(sizeof(struct node));

    if (newnode == NULL)
    {
        printf("Stack Overflow.\n");
        return;
    }

    printf("Enter value: ");
    scanf("%d", &value);

    newnode->data = value;
    newnode->next = top;
    top = newnode;

    printf("Element pushed successfully.\n");
}

void pop()
{
    struct node *temp;

    if (top == NULL)
    {
        printf("Stack Underflow.\n");
    }
    else
    {
        temp = top;
        printf("Deleted element: %d\n", temp->data);

        top = top->next;
        free(temp);
    }
}

void display()
{
    struct node *temp;

    if (top == NULL)
    {
        printf("Stack is Empty.\n");
    }
    else
    {
        temp = top;

        printf("Stack Elements:\n");

        while (temp != NULL)
        {
            printf("%d\n", temp->data);
            temp = temp->next;
        }
    }
}

int main()
{
    int choice;

    do
    {
        printf("\n--- STACK USING LINKED LIST ---\n");
        printf("1. PUSH\n");
        printf("2. POP\n");
        printf("3. DISPLAY\n");
        printf("4. EXIT\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                push();
                break;

            case 2:
                pop();
                break;

            case 3:
                display();
                break;

            case 4:
                printf("Exiting Program.\n");
                break;

            default:
                printf("Invalid Choice.\n");
        }

    } while (choice != 4);

    while (top != NULL)
    {
        struct node *temp = top;
        top = top->next;
        free(temp);
    }

    return 0;
}
