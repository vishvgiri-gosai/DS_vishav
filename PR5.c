#include <stdio.h>
#include <stdlib.h>

struct node
{
    int data;
    struct node *next;
};

struct node *last = NULL;

void insertEnd()
{
    struct node *newnode;
    int value;

    newnode = (struct node *)malloc(sizeof(struct node));

    if (newnode == NULL)
    {
        printf("Memory not available.\n");
        return;
    }

    printf("Enter value: ");
    scanf("%d", &value);

    newnode->data = value;

    if (last == NULL)
    {
        last = newnode;
        newnode->next = newnode;
    }
    else
    {
        newnode->next = last->next;
        last->next = newnode;
        last = newnode;
    }

    printf("Node inserted successfully.\n");
}

void insertBefore()
{
    struct node *newnode, *temp;
    int value, pos, i, count = 0;

    if (last != NULL)
    {
        temp = last->next;

        do
        {
            count++;
            temp = temp->next;
        } while (temp != last->next);
    }

    printf("Enter position: ");
    scanf("%d", &pos);

    if (pos < 1 || pos > count)
    {
        printf("Invalid position.\n");
        return;
    }

    newnode = (struct node *)malloc(sizeof(struct node));

    if (newnode == NULL)
    {
        printf("Memory not available.\n");
        return;
    }

    printf("Enter value: ");
    scanf("%d", &value);

    newnode->data = value;

    temp = last->next;

    if (pos == 1)
    {
        newnode->next = temp;
        last->next = newnode;
    }
    else
    {
        for (i = 1; i < pos - 1; i++)
            temp = temp->next;

        newnode->next = temp->next;
        temp->next = newnode;
    }

    printf("Node inserted successfully.\n");
}

void deleteFirst()
{
    struct node *temp;

    if (last == NULL)
    {
        printf("List is Empty.\n");
        return;
    }

    temp = last->next;

    printf("Deleted node: %d\n", temp->data);

    if (temp == last)
        last = NULL;
    else
        last->next = temp->next;

    free(temp);
}

void deleteAfter()
{
    struct node *temp, *del;
    int pos, i, count = 0;

    if (last == NULL)
    {
        printf("List is Empty.\n");
        return;
    }

    temp = last->next;

    do
    {
        count++;
        temp = temp->next;
    } while (temp != last->next);

    printf("Enter position: ");
    scanf("%d", &pos);

    if (pos < 1 || pos > count)
    {
        printf("Invalid position.\n");
        return;
    }

    temp = last->next;

    for (i = 1; i < pos; i++)
        temp = temp->next;

    del = temp->next;

    printf("Deleted node: %d\n", del->data);

    if (del == temp)
        last = NULL;
    else
    {
        temp->next = del->next;

        if (del == last)
            last = temp;
    }

    free(del);
}

void display()
{
    struct node *temp;

    if (last == NULL)
    {
        printf("List is Empty.\n");
        return;
    }

    temp = last->next;

    printf("Circular Linked List: ");

    do
    {
        printf("%d ", temp->data);
        temp = temp->next;
    } while (temp != last->next);

    printf("\n");
}

int main()
{
    int choice;

    do
    {
        printf("\n1. Insert at End");
        printf("\n2. Insert Before Position");
        printf("\n3. Delete First Node");
        printf("\n4. Delete After Position");
        printf("\n5. Display");
        printf("\n6. Exit");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                insertEnd();
                break;

            case 2:
                insertBefore();
                break;

            case 3:
                deleteFirst();
                break;

            case 4:
                deleteAfter();
                break;

            case 5:
                display();
                break;

            case 6:
                printf("Program Exited.\n");
                break;

            default:
                printf("Invalid Choice.\n");
        }

    } while (choice != 6);

    while (last != NULL)
        deleteFirst();

    return 0;
}
