#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *prev;
    struct node *next;
};

struct node *head = NULL;

void insert_end()
{
    struct node *newnode, *temp;

    newnode = (struct node*)malloc(sizeof(struct node));

    printf("Enter data: ");
    scanf("%d", &newnode->data);

    newnode->next = NULL;

    if(head == NULL)
    {
        newnode->prev = NULL;
        head = newnode;
    }
    else
    {
        temp = head;

        while(temp->next != NULL)
            temp = temp->next;

        temp->next = newnode;
        newnode->prev = temp;
    }
}

void delete_before_position()
{
    struct node *temp, *del;
    int pos, i;

    if(head == NULL || head->next == NULL)
    {
        printf("Deletion is not possible\n");
        return;
    }

    printf("Enter position: ");
    scanf("%d", &pos);

    if(pos <= 2)
    {
        printf("No node exists before this position\n");
        return;
    }

    temp = head;

    for(i = 1; i < pos; i++)
    {
        if(temp == NULL)
            break;

        temp = temp->next;
    }

    if(temp == NULL)
    {
        printf("Invalid Position\n");
        return;
    }

    del = temp->prev->prev;

    temp->prev->prev = del->prev;

    if(del->prev != NULL)
        del->prev->next = temp->prev;
    else
        head = temp->prev;

    free(del);

    printf("Node deleted successfully\n");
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
        printf("\n1. INSERT AT END");
        printf("\n2. DELETE BEFORE POSITION");
        printf("\n3. DISPLAY");
        printf("\n4. EXIT");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1: insert_end(); break;
            case 2: delete_before_position(); break;
            case 3: display(); break;
            case 4: return 0;
            default: printf("Invalid Choice\n");
        }
    }

    return 0;
}