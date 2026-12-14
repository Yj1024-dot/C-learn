#include <stdio.h>
#include <stdbool.h>
#define QUEUE_SIZE 5

int queue[QUEUE_SIZE];
int front = 0, rear = 0;

void make_empty(void);
bool is_empty(void);
bool is_full(void);
bool enqueue(int value);
int dequeue(void);

void make_empty(void)
{
    front = 0;
    rear = 0;}
bool is_empty(void)
{
    return front == rear;}
bool is_full(void)
{
    return (rear + 1) % QUEUE_SIZE == front;}
bool enqueue(int value)
{
    if (is_full()) {
        return false;}
    queue[rear] = value;
    rear = (rear + 1) % QUEUE_SIZE;
    return true;}
int dequeue(void)
{
    int value = queue[front];
    front = (front + 1) % QUEUE_SIZE;
    return value;}
int main(void)
{
    int m, op, x;
    if (scanf("%d", &m) != 1) {
        return 0;}
    for (int i = 0; i < m; i++) {
        if (scanf("%d", &op) != 1) {
            return 0;}
        switch (op) {
        case 1:
            if (scanf("%d", &x) != 1) {
                return 0; }
            if (!enqueue(x)) {
                printf("FULL\n");}
            break;
        case 2:
            if (is_empty()) {
                printf("EMPTY\n");
            } else {
                printf("%d\n", dequeue());}
            break;
        case 3:
            printf("%s\n", is_empty() ? "YES" : "NO");
            break;
        case 4:
            make_empty();
            break;
        default:
            break;
        }
    }
    return 0;
}
