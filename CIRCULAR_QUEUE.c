PROGRAM: 

#include <stdio.h>
#include <stdlib.h>

// Node structure
struct Node {
    int data;
    struct Node* next;
};

// Circular Queue structure
struct CircularQueue {
    struct Node* front;
    struct Node* rear;
};

// Function to create a new node
struct Node* createNode(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    if (!newNode) {
        printf("Memory allocation failed\n");
        exit(1);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

// Function to initialize the queue
struct CircularQueue* createQueue() {
    struct CircularQueue* queue = (struct CircularQueue*)malloc(sizeof(struct CircularQueue));
    queue->front = queue->rear = NULL;
    return queue;
}

// Enqueue operation
void enqueue(struct CircularQueue* queue, int data) {
    struct Node* newNode = createNode(data);
    if (queue->front == NULL) {
        queue->front = queue->rear = newNode;
        queue->rear->next = queue->front; // Circular link
    } else {
        queue->rear->next = newNode;
        queue->rear = newNode;
        queue->rear->next = queue->front; // Maintain circular link
    }
    printf("Enqueued: %d\n", data);
}

// Dequeue operation
int dequeue(struct CircularQueue* queue) {
    if (queue->front == NULL) {
        printf("Queue is empty!\n");
        return -1;
    }

    int data;
    if (queue->front == queue->rear) { // Only one element
        data = queue->front->data;
        free(queue->front);
        queue->front = queue->rear = NULL;
    } else {
        struct Node* temp = queue->front;
        data = temp->data;
        queue->front = queue->front->next;
        queue->rear->next = queue->front; // Maintain circular link
        free(temp);
    }
    printf("Dequeued: %d\n", data);
    return data;
}

// Display the queue
void displayQueue(struct CircularQueue* queue) {
    if (queue->front == NULL) {
        printf("Queue is empty!\n");
        return;
    }

    struct Node* temp = queue->front;
    printf("Queue: ");
    do {
        printf("%d ", temp->data);
        temp = temp->next;
    } while (temp != queue->front);
    printf("\n");
}

// Peek operation
void peek(struct CircularQueue* queue) {
    if (queue->front == NULL) {
        printf("Queue is empty!\n");
    } else {
        printf("Front element: %d\n", queue->front->data);
    }
}

// Main function with menu
int main() {
    struct CircularQueue* queue = createQueue();
    int choice, value;

    do {
        printf("\n--- Circular Queue Menu ---\n");
        printf("1. Enqueue\n");
        printf("2. Dequeue\n");
        printf("3. Display Queue\n");
        printf("4. Peek\n");    // Peek is now option 4
        printf("5. Exit\n");    // Exit moved to option 5
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to enqueue: ");
                scanf("%d", &value);
                enqueue(queue, value);
                break;

            case 2:
                dequeue(queue);
                break;

            case 3:
                displayQueue(queue);
                break;

            case 4:
                peek(queue);
                break;

            case 5:
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice! Please select a valid option.\n");
        }

    } while (choice != 5);

    return 0;
}
