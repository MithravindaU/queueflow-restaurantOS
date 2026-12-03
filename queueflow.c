#include <stdio.h>
#include <string.h>

#define MAX 100
#define ITEM_SIZE 50

typedef struct {
    int orderId;
    char item[ITEM_SIZE];
} Order;

typedef struct {
    Order orders[MAX];
    int front, rear;
} Queue;

typedef struct {
    Order orders[MAX];
    int top;
} Stack;

void initQueue(Queue *q) {
    q->front = q->rear = -1;
}

int isQueueEmpty(const Queue *q) {
    return q->front == -1;
}

int isQueueFull(const Queue *q) {
    return (q->rear + 1) % MAX == q->front;
}

int enqueue(Queue *q, Order order) {
    if (isQueueFull(q)) {
        printf("\nOrder queue is full! Cannot accept more orders.\n");
        return 0;
    }

    if (isQueueEmpty(q)) {
        q->front = q->rear = 0;
    } else {
        q->rear = (q->rear + 1) % MAX;
    }

    q->orders[q->rear] = order;
    printf("Order #%d for '%s' placed successfully.\n", order.orderId, order.item);
    return 1;
}

Order dequeue(Queue *q) {
    Order order = {-1, ""};

    if (isQueueEmpty(q)) {
        printf("\nNo pending orders.\n");
        return order;
    }

    order = q->orders[q->front];

    if (q->front == q->rear) {
        q->front = q->rear = -1;
    } else {
        q->front = (q->front + 1) % MAX;
    }

    return order;
}

void displayQueue(const Queue *q) {
    if (isQueueEmpty(q)) {
        printf("\nNo pending orders.\n");
        return;
    }

    printf("\n--- Pending Orders (Oldest First) ---\n");
    int i = q->front;

    while (1) {
        printf("- Order #%d : %s\n", q->orders[i].orderId, q->orders[i].item);
        if (i == q->rear) break;
        i = (i + 1) % MAX;
    }
}

void initStack(Stack *s) {
    s->top = -1;
}

int isStackEmpty(const Stack *s) {
    return s->top == -1;
}

int isStackFull(const Stack *s) {
    return s->top == MAX - 1;
}

int push(Stack *s, Order order) {
    if (isStackFull(s)) {
        printf("\nCompleted-orders history is full. Process no more orders until one is retrieved.\n");
        return 0;
    }

    s->orders[++s->top] = order;
    printf("Order #%d completed and stored.\n", order.orderId);
    return 1;
}

Order pop(Stack *s) {
    Order order = {-1, ""};

    if (isStackEmpty(s)) {
        printf("\nNo completed orders yet.\n");
        return order;
    }

    return s->orders[s->top--];
}

void displayStack(const Stack *s) {
    if (isStackEmpty(s)) {
        printf("\nNo completed orders yet.\n");
        return;
    }

    printf("\n--- Completed Orders (Latest First) ---\n");
    for (int i = s->top; i >= 0; i--) {
        printf("- Order #%d : %s\n", s->orders[i].orderId, s->orders[i].item);
    }
}

/* Read a menu choice safely, including non-numeric input. */
int readChoice(void) {
    char line[32];
    char extra;

    if (!fgets(line, sizeof(line), stdin)) return 6;
    if (sscanf(line, " %d %c", &(int){0}, &extra) != 1) return -1;

    int choice;
    if (sscanf(line, "%d", &choice) != 1) return -1;
    return choice;
}

/* Read one non-empty item name without overflowing the buffer. */
int readItem(char item[ITEM_SIZE]) {
    if (!fgets(item, ITEM_SIZE, stdin)) return 0;

    size_t len = strlen(item);
    if (len > 0 && item[len - 1] == '\n') {
        item[len - 1] = '\0';
    } else {
        int ch = getchar();
        if (ch != '\n' && ch != EOF) {
            while (ch != '\n' && ch != EOF) ch = getchar();
            printf("Item name is too long (maximum %d characters).\\n", ITEM_SIZE - 1);
            return 0;
        }
    }

    if (item[0] == '\0') {
        printf("Item name cannot be empty.\n");
        return 0;
    }

    return 1;
}

int main(void) {
    Queue pendingOrders;
    Stack completedOrders;
    int choice;
    int nextOrderId = 1;
    char item[ITEM_SIZE];

    initQueue(&pendingOrders);
    initStack(&completedOrders);

    printf("=== QUEUEFLOW RESTAURANT ORDER MANAGEMENT ===\n");

    do {
        printf("\n===== Main Menu =====\n");
        printf("1. Place Order\n");
        printf("2. View Pending Orders\n");
        printf("3. Process Next Order\n");
        printf("4. View Completed Orders\n");
        printf("5. Retrieve Last Completed Order\n");
        printf("6. Exit\n");
        printf("Enter your choice: ");

        choice = readChoice();

        switch (choice) {
            case 1: {
                printf("Enter food item (max %d characters): ", ITEM_SIZE - 1);
                if (!readItem(item)) break;

                Order newOrder;
                newOrder.orderId = nextOrderId;
                strcpy(newOrder.item, item);

                if (enqueue(&pendingOrders, newOrder)) {
                    nextOrderId++;
                }
                break;
            }

            case 2:
                displayQueue(&pendingOrders);
                break;

            case 3:
                if (isStackFull(&completedOrders)) {
                    printf("\nCompleted-orders history is full. Retrieve an order before processing another.\n");
                    break;
                } else {
                    Order nextOrder = dequeue(&pendingOrders);
                    if (nextOrder.orderId != -1) {
                        push(&completedOrders, nextOrder);
                    }
                }
                break;

            case 4:
                displayStack(&completedOrders);
                break;

            case 5: {
                Order lastOrder = pop(&completedOrders);
                if (lastOrder.orderId != -1) {
                    printf("\nRetrieved last completed order: #%d - %s\n",
                           lastOrder.orderId, lastOrder.item);
                }
                break;
            }

            case 6:
                printf("\nExiting system. Thank you!\n");
                break;

            case -1:
                printf("\nInvalid input. Enter a menu number from 1 to 6.\n");
                break;

            default:
                printf("\nInvalid choice! Please choose 1 to 6.\n");
        }
    } while (choice != 6);

    return 0;
}
