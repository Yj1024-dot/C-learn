#include <stdio.h>
#define STACK_SIZE 5
void make_empty(int *top);
int is_empty(const int *top);
int is_full(const int *top);
void push(int contents[], int *top, int value);
int pop(int contents[], int *top);
void make_empty(int *top)
{
    *top = 0;
}
int is_empty(const int *top)
{
    return (*top == 0);
}
int is_full(const int *top)
{
    return (*top == STACK_SIZE);
}
void push(int contents[], int *top, int value)
{
    if (is_full(top))
    {
        printf("Error: Stack is full!\n");
        return;
    }

    contents[*top] = value;
    (*top)++;
}
int pop(int contents[], int *top)
{
    if (is_empty(top))
    {
        printf("Error: Stack is empty!\n");
        return -1;
    }

    (*top)--;
    return contents[*top];
}
int main(void)
{
    int contents[STACK_SIZE];
    int top = 0;

    push(contents, &top, 10);
    push(contents, &top, 20);
    push(contents, &top, 30);

    printf("Pop: %d\n", pop(contents, &top));
    printf("Pop: %d\n", pop(contents, &top));

    if (is_empty(&top))
        printf("Stack is empty.\n");

    make_empty(&top);

    return 0;
}
