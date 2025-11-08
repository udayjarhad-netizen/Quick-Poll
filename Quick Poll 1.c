#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_POLLS 5
#define MAX_OPTIONS 10
#define MAX_QUESTION_LEN 100

typedef struct OptionNode {
    char option[50];
    int votes;
    struct OptionNode *next;
} OptionNode;

typedef struct {
    char question[MAX_QUESTION_LEN];
    OptionNode *options[10]; // hash map buckets
    int optionCount;
} Poll;

typedef struct QueueNode {
    Poll poll;
    struct QueueNode *next;
} QueueNode;

typedef struct {
    QueueNode *front;
    QueueNode *rear;
    int size;
} Queue;

void initQueue(Queue *q);
void enqueue(Queue *q, Poll p);
void dequeue(Queue *q);
void createPoll(Poll *p);
void vote(Poll *p);
void displayResults(const Poll *p);
int hashFunction(const char *str);
void addOption(Poll *p, const char *option);
void freePoll(Poll *p);

int main() {
    Queue pollQueue;
    initQueue(&pollQueue);

    Poll currentPoll;

    createPoll(&currentPoll);
    enqueue(&pollQueue, currentPoll);

    vote(&currentPoll);
    displayResults(&currentPoll);

    return 0;
}

void initQueue(Queue *q) {
    q->front = q->rear = NULL;
    q->size = 0;
}

void enqueue(Queue *q, Poll p) {
    QueueNode *newNode = (QueueNode *)malloc(sizeof(QueueNode));
    newNode->poll = p;
    newNode->next = NULL;

    if (q->rear == NULL)
        q->front = q->rear = newNode;
    else {
        q->rear->next = newNode;
        q->rear = newNode;
    }

    q->size++;
    if (q->size > MAX_POLLS) dequeue(q);
}

void dequeue(Queue *q) {
    if (q->front == NULL) return;
    QueueNode *temp = q->front;
    q->front = q->front->next;
    freePoll(&temp->poll);
    free(temp);
    if (q->front == NULL) q->rear = NULL;
    q->size--;
}

void createPoll(Poll *p) {
    for (int i = 0; i < 10; i++) p->options[i] = NULL;
    p->optionCount = 0;

    printf("Enter your poll question:\n");
    fgets(p->question, sizeof(p->question), stdin);
    p->question[strcspn(p->question, "\n")] = '\0';

    int n;
    printf("How many options do you want to add? (max %d): ", MAX_OPTIONS);
    scanf("%d", &n);
    getchar();

    for (int i = 0; i < n; i++) {
        char option[50];
        printf("Enter option %d: ", i + 1);
        fgets(option, sizeof(option), stdin);
        option[strcspn(option, "\n")] = '\0';
        addOption(p, option);
    }
    p->optionCount = n;
}

void vote(Poll *p) {
    int numVotes;
    printf("\nHow many votes do you want to cast? ");
    scanf("%d", &numVotes);
    getchar();

    for (int i = 0; i < numVotes; i++) {
        char choice[50];
        printf("Enter your vote (type exact option name): ");
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = '\0';

        int hash = hashFunction(choice);
        OptionNode *temp = p->options[hash];
        int found = 0;

        while (temp != NULL) {
            if (strcmp(temp->option, choice) == 0) {
                temp->votes++;
                found = 1;
                break;
            }
            temp = temp->next;
        }

        if (!found)
            printf("Invalid option. Vote not counted.\n");
        else {
            printf("\n--- Live Results After Vote %d ---\n", i + 1);
            displayResults(p);
            printf("-------------------------------\n\n");
        }
    }
}

void displayResults(const Poll *p) {
    printf("Poll Question: %s\n", p->question);

    int printed = 0;
    for (int i = 0; i < 10; i++) {
        OptionNode *temp = p->options[i];
        while (temp != NULL) {
            printf("%s: %d votes\n", temp->option, temp->votes);
            printed++;
            temp = temp->next;
        }
    }
    if (printed == 0)
        printf("No options found.\n");
}

int hashFunction(const char *str) {
    int sum = 0;
    for (int i = 0; str[i] != '\0'; i++)
        sum += str[i];
    return sum % 10;
}

void addOption(Poll *p, const char *option) {
    int hash = hashFunction(option);
    OptionNode *newNode = (OptionNode *)malloc(sizeof(OptionNode));
    strcpy(newNode->option, option);
    newNode->votes = 0;
    newNode->next = p->options[hash];
    p->options[hash] = newNode;
}

void freePoll(Poll *p) {
    for (int i = 0; i < 10; i++) {
        OptionNode *temp = p->options[i];
        while (temp != NULL) {
            OptionNode *toDelete = temp;
            temp = temp->next;
            free(toDelete);
        }
        p->options[i] = NULL;
    }
}
