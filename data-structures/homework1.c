#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int index;
    struct Node* prev;
    struct Node* next;
} Node;

// Function prototypes
Node* createTable(int N);
void startGame(int N, Node* head);
Node* removePlayer(Node* current, int direction, int steps);
void printTable(Node* head, int removed_index);

Node* createTable(int N){
    Node* head = (Node*)malloc(sizeof(Node));
    head->index = 1;
    head->prev = NULL;
    head->next = NULL;

    Node* current = head;
    for (int i = 2; i <= N; i++) {
        Node* newNode = (Node*)malloc(sizeof(Node));
        newNode->index = i;
        newNode->prev = current;
        newNode->next = NULL;
        current->next = newNode;
        current = newNode;
    }
    
    // To make it circular
    current->next = head;
    head->prev = current;

    return head;
}

void startGame(int N, Node* head) {
    // We keep track of the node with the smallest index to ensure we can print the remaining players in order.
    Node* smallest_index_node = head;

    // This is the starting node of the game, it does not actually exist in the table.
    // It serves as a reference point for the first move.
    Node* startingNode = (Node*)malloc(sizeof(Node));
    startingNode->index = -1;
    startingNode->next = head; // Start at the first node
    startingNode->prev = head->prev; // Start before the first node
    Node* current, *prev = startingNode;
    int i;
    for(i = 0; i < N - 1; i++) {
        int steps, direction; 
        scanf("%d %d", &direction, &steps); 
        // We use the previous node to determine the current position before removing a player.
        current = removePlayer(prev, direction, steps);
        if(smallest_index_node->index == current->index) {
            smallest_index_node = current->next; // Update the smallest index node if it is removed
        }
        free(prev);

        printf("%d - Yon: %d Adim Sayisi: %d\n", i + 1, direction, steps); 
        printf("Cikarilan sayi: %d\n", current->index);
        printf("Son durum: ");
        printTable(smallest_index_node, current->index);
        printf("\n");
        prev = current; // Update prev to the current node for the next iteration
    }
    printf("Son Kalan Kisi: %d\n", smallest_index_node->index); // Print the last remaining index
    free(smallest_index_node);
    free(current);
}

Node* removePlayer(Node* current, int direction, int steps) {
    for (int i = 0; i < steps; i++) {
        if (direction == -1) { 
            // Move counter clockwise
            current = current->prev;
        } 
        else if (direction == 1){ 
            // Move clockwise
            current = current->next;
        }
        else{
            printf("Invalid direction: %d\n", direction);
            exit(1);
        }
    }
    // Remove the player at current
    current->prev->next = current->next;
    current->next->prev = current->prev;
    return current;
}

void printTable(Node* head, int removed_index) {
    int specified_removed_index = 0;
    Node* current = head;

    do {
        if(current->index > removed_index && !specified_removed_index) {
            printf("[%d]<->", removed_index); // Print the removed index in brackets
            specified_removed_index = 1;
        }
        printf("%d<->", current->index);
        current = current->next;
    } while (current != head);

    // If the removed index is the largest, we need to print it at the end of the list.
    if(!specified_removed_index) {
        printf("[%d]<->", removed_index);
    }
    printf("%d ", current->index);

    printf("\n");
}

int main() {
    int N;
    scanf("%d", &N);
    Node* head = createTable(N);
    startGame(N, head);
    return 0;
}