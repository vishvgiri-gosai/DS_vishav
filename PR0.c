#include <stdio.h>
#include <stdlib.h>

struct node
{
    int info;
    struct node *next;
};

struct node *insertFront(struct node *head, int value)
{
    struct node *newnode;

    newnode = (struct node *)malloc(sizeof(struct node));

    if (newnode == NULL)
    {
        printf("Memory allocation failed.\n");
        return head;
    }

    newnode->info = value;
    newnode->next = head;
    head = newnode;

    return head;
}

struct node *insertEnd(struct node *head, int value)
{
    struct node *newnode, *temp;

    newnode = (struct node *)malloc(sizeof(struct node));

    if (newnode == NULL)
    {
        printf("Memory allocation failed.\n");
        return head;
    }

    newnode->info = value;
    newnode->next = NULL;

    if (head == NULL)
        head = newnode;
    else
    {
        temp = head;

        while (temp->next != NULL)
            temp = temp->next;

        temp->next = newnode;
    }

    return head;
}

struct node *insertAscending(struct node *head, int value)
{
    struct node *newnode, *temp;

    newnode = (struct node *)malloc(sizeof(struct node));

    if (newnode == NULL)
    {
        printf("Memory allocation failed.\n");
        return head;
    }

    newnode->info = value;
    newnode->next = NULL;

    if (head == NULL || value < head->info)
    {
        newnode->next = head;
        head = newnode;
    }
    else
    {
        temp = head;

        while (temp->next != NULL &&
               temp->next->info <= value)
        {
            temp = temp->next;
        }

        newnode->next = temp->next;
        temp->next = newnode;
    }

    return head;
}

struct node *deleteFirst(struct node *head)
{
    struct node *temp;

    if (head == NULL)
        printf("Linked List is Empty.\n");
    else
    {
        temp = head;
        head = head->next;
        free(temp);

        printf("First node deleted successfully.\n");
    }

    return head;
}

struct node *deleteBefore(struct node *head, int pos)
{
    struct node *temp, *del;
    int i;

    if (head == NULL || pos <= 1)
    {
        printf("Invalid position.\n");
        return head;
    }

    temp = head;

    for (i = 1; i < pos - 2 && temp != NULL; i++)
        temp = temp->next;

    if (temp == NULL || temp->next == NULL ||
        temp->next->next == NULL)
    {
        printf("Invalid position.\n");
    }
    else
    {
        del = temp->next;
        temp->next = del->next;
        free(del);

        printf("Node before position deleted successfully.\n");
    }

    return head;
}

struct node *deleteAfter(struct node *head, int pos)
{
    struct node *temp, *del;
    int i;

    if (head == NULL || pos < 1)
    {
        printf("Invalid position.\n");
        return head;
    }

    temp = head;

    for (i = 1; i < pos && temp != NULL; i++)
        temp = temp->next;

    if (temp == NULL || temp->next == NULL)
    {
        printf("Invalid position.\n");
    }
    else
    {
        del = temp->next;
        temp->next = del->next;
        free(del);

        printf("Node after position deleted successfully.\n");
    }

    return head;
}

void display(struct node *head)
{
    struct node *temp;

    if (head == NULL)
        printf("Linked List is Empty.\n");
    else
    {
        temp = head;

        printf("Linked List: ");

        while (temp != NULL)
        {
            printf("%d -> ", temp->info);
            temp = temp->next;
        }

        printf("NULL\n");
    }
}

int main()
{
    struct node *head = NULL;
    int choice, value, pos;

    do
    {
        printf("\n--- SINGLY LINKED LIST ---\n");
        printf("1. Insert at Front\n");
        printf("2. Insert at End\n");
        printf("3. Insert in Ascending Order\n");
        printf("4. Delete First Node\n");
        printf("5. Delete Node Before Position\n");
        printf("6. Delete Node After Position\n");
        printf("7. Display List\n");
        printf("8. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter value: ");
                scanf("%d", &value);
                head = insertFront(head, value);
                break;

            case 2:
                printf("Enter value: ");
                scanf("%d", &value);
                head = insertEnd(head, value);
                break;

            case 3:
                printf("Enter value: ");
                scanf("%d", &value);
                head = insertAscending(head, value);
                break;

            case 4:
                head = deleteFirst(head);
                break;

            case 5:
                printf("Enter position: ");
                scanf("%d", &pos);
                head = deleteBefore(head, pos);
                break;

            case 6:
                printf("Enter position: ");
                scanf("%d", &pos);
                head = deleteAfter(head, pos);
                break;

            case 7:
                display(head);
                break;

            case 8:
                printf("Exiting Program.\n");
                break;

            default:
                printf("Invalid Choice.\n");
        }

    } while (choice != 8);

    return 0;
}

