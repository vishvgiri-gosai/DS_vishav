#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *front = NULL;
struct node *rear = NULL;

void insert()
{
    struct node *newnode;
    int value;

    newnode = (struct node *)malloc(sizeof(struct node));

    if (newnode == NULL)
    {
        printf("Queue Overflow.\n");
        return;
    }

    printf("Enter value: ");
    scanf("%d", &value);

    newnode->data = value;
    newnode->next = NULL;

    if (front == NULL)
    {
        front = newnode;
        rear = newnode;
    }
    else
    {
        rear->next = newnode;
        rear = newnode;
    }

    printf("Element inserted successfully.\n");
}

void delete()
{
    struct node *temp;

    if (front == NULL)
    {
        printf("Queue Underflow.\n");
    }
    else
    {
        temp = front;

        printf("Deleted element: %d\n", temp->data);

        front = front->next;

        if (front == NULL)
            rear = NULL;

        free(temp);
    }
}

void display()
{
    struct node *temp;

    if (front == NULL)
    {
        printf("Queue is Empty.\n");
    }
    else
    {
        temp = front;

        printf("Queue Elements: ");

        while (temp != NULL)
        {
            printf("%d ", temp->data);
            temp = temp->next;
        }

        printf("\n");
    }
}

int main()
{
    int choice;

    do
    {
        printf("\n--- QUEUE USING LINKED LIST ---\n");
        printf("1. INSERT\n");
        printf("2. DELETE\n");
        printf("3. DISPLAY\n");
        printf("4. EXIT\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                insert();
                break;

            case 2:
                delete();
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

    while (front != NULL)
    {
        struct node *temp = front;
        front = front->next;
        free(temp);
    }

    rear = NULL;

    return 0;
}
