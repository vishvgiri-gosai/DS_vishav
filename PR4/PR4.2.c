#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *prev;
    struct node *next;
};

struct node *head = NULL;

void delete_last()
{
    struct node *temp;

    if(head == NULL)
    {
        printf("List is Empty\n");
    }
    else if(head->next == NULL)
    {
        free(head);
        head = NULL;
        printf("Last node deleted successfully\n");
    }
    else
    {
        temp = head;

        while(temp->next != NULL)
            temp = temp->next;

        temp->prev->next = NULL;

        free(temp);

        printf("Last node deleted successfully\n");
    }
}

void display()
{
    struct node *temp = head;

    if(head == NULL)
    {
        printf("List is Empty\n");
        return;
    }

    printf("Doubly Linked List: ");

    while(temp != NULL)
    {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

int main()
{
    int choice;

    while(1)
    {
        printf("\n1. DELETE LAST NODE");
        printf("\n2. DISPLAY");
        printf("\n3. EXIT");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                delete_last();
                break;

            case 2:
                display();
                break;

            case 3:
                return 0;

            default:
                printf("Invalid Choice\n");
        }
    }

    return 0;
}