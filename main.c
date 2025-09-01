#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Doubly linked list node
typedef struct Node {
    int data;
    struct Node* prev;
    struct Node* next;
} Node;

// Create new node
Node* createNode(int data) {
    Node* newNode = (Node*) malloc(sizeof(Node));
    if (newNode == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    newNode->data = data;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

// Insert node at the end
void insertEnd(Node** head, int data) {
    Node* newNode = createNode(data);
    if (*head == NULL) {
        *head = newNode;
        return;
    }
    Node* temp = *head;
    while (temp->next != NULL)
        temp = temp->next;
    temp->next = newNode;
    newNode->prev = temp;
}

// Bubble sort for doubly linked list (swap data only)
void bubbleSort(Node* head) {
    if (head == NULL) return;
    int swapped;
    Node* ptr;
    Node* last = NULL;

    do {
        swapped = 0;
        ptr = head;
        while (ptr->next != last) {
            if (ptr->data > ptr->next->data) {
                int temp = ptr->data;
                ptr->data = ptr->next->data;
                ptr->next->data = temp;
                swapped = 1;
            }
            ptr = ptr->next;
        }
        last = ptr;
    } while (swapped);
}

// Remove duplicates from sorted doubly linked list
void removeDuplicates(Node* head) {
    if (head == NULL) return;
    Node* current = head;

    while (current->next != NULL) {
        if (current->data == current->next->data) {
            // Duplicate found -> remove next node
            Node* dup = current->next;
            current->next = dup->next;
            if (dup->next != NULL) {
                dup->next->prev = current;
            }
            free(dup);
        } else {
            current = current->next; // Move forward only if no deletion
        }
    }
}

// Print list in rows of 10
void printList(Node* head) {
    int count = 0;
    while (head != NULL) {
        printf("%3d ", head->data);
        head = head->next;
        count++;
        if (count % 10 == 0) printf("\n");
    }
    if (count % 10 != 0) printf("\n");
}

int main() {
    Node* head = NULL;
    srand(time(NULL));

    // Create 200 random numbers [0,49]
    for (int i = 0; i < 200; i++) {
        insertEnd(&head, rand() % 50);
    }

    printf("List before sorting:\n");
    printList(head);

    // Sort the list
    bubbleSort(head);

    printf("\nList after sorting:\n");
    printList(head);

    // Remove duplicates
    removeDuplicates(head);

    printf("\nList after removing duplicates:\n");
    printList(head);

    return 0;
}

