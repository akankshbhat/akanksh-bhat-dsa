#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
};

struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

void append(struct Node** head, int data) {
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
    newNode->prev = temp;
}

void insertLeft(struct Node** head, int targetData, int newData) {
    if (*head == NULL) {
        printf("List is empty. Cannot find target %d.\n", targetData);
        return;
    }

    struct Node* temp = *head;
    while (temp != NULL && temp->data != targetData) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Node with value %d not found.\n", targetData);
        return;
    }

    struct Node* newNode = createNode(newData);
    newNode->next = temp;
    newNode->prev = temp->prev;

    if (temp->prev == NULL) {
        *head = newNode;
    } else {
        temp->prev->next = newNode;
    }

    temp->prev = newNode;
    printf("Inserted %d to the left of %d.\n", newData, targetData);
}

void deleteByValue(struct Node** head, int value) {
    if (*head == NULL) {
        printf("List is empty. Nothing to delete.\n");
        return;
    }

    struct Node* temp = *head;
    while (temp != NULL && temp->data != value) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Node with value %d not found.\n", value);
        return;
    }

    if (temp == *head) {
        *head = temp->next;
    }

    if (temp->next != NULL) {
        temp->next->prev = temp->prev;
    }

    if (temp->prev != NULL) {
        temp->prev->next = temp->next;
    }

    free(temp);
    printf("Deleted node with value %d.\n", value);
}

void display(struct Node* head) {
    if (head == NULL) {
        printf("List is empty.\n");
        return;
    }

    struct Node* temp = head;
    printf("Doubly Linked List: NULL <-> ");
    while (temp != NULL) {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

int main() {
    struct Node* head = NULL;

    append(&head, 10);
    append(&head, 20);
    append(&head, 30);
    append(&head, 40);
    display(head);

    insertLeft(&head, 30, 25);
    insertLeft(&head, 10, 5);
    display(head);


    deleteByValue(&head, 20);
    deleteByValue(&head, 5);
    deleteByValue(&head, 40);
    display(head);

    return 0;
}

