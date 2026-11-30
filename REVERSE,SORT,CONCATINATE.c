#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

void insertEnd(struct Node** head, int data) {
    struct Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    struct Node* temp = *head;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = newNode;
}

void display(struct Node* head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }
    struct Node* temp = head;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void sortList(struct Node *head)
{
    struct Node *temp, *current;
    int swap;

    if (head == NULL)
        return;

    for (temp = head; temp->next != NULL; temp = temp->next)
    {
        for (current = temp->next; current != NULL; current = current->next)
        {
            if (temp->data > current->data)
            {
                swap = temp->data;
                temp->data = current->data;
                current->data = swap;
            }
        }
    }
}

void reverseList(struct Node** head) {
    struct Node* prev = NULL;
    struct Node* current = *head;
    struct Node* next = NULL;

    while (current != NULL) {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    *head = prev;
}

struct Node* concatenate(struct Node* head1, struct Node* head2) {
    if (head1 == NULL) return head2;
    if (head2 == NULL) return head1;

    struct Node* temp = head1;
    while (temp->next != NULL) {
        temp = temp->next;
    }
    temp->next = head2;
    return head1;
}

int main() {
    struct Node* list1 = NULL;
    struct Node* list2 = NULL;

    insertEnd(&list1, 40);
    insertEnd(&list1, 15);
    insertEnd(&list1, 60);
    insertEnd(&list1, 72);

    printf("Original List 1: ");
    display(list1);

    sortList(list1);
    printf("Sorted List 1:   ");
    display(list1);

    reverseList(&list1);
    printf("Reversed List 1: ");
    display(list1);

    insertEnd(&list2, 5);
    insertEnd(&list2, 15);
    insertEnd(&list2, 25);

    printf("\nList 2:          ");
    display(list2);

    list1 = concatenate(list1, list2);
    printf("Concatenated:    ");
    display(list1);

    return 0;
}
