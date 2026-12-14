#include <stdio.h>

int count_move(int increment)
{
    static int count = 0;
    if (increment == 1) {
        count++;
    }
    return count;
}

void hanoi(int n, char from, char aux, char to)
{
    if (n == 1) {
        printf("Move disk from %c to %c\n", from, to);
        count_move(1);
        return;
    }
    hanoi(n - 1, from, to, aux);
    printf("Move disk from %c to %c\n", from, to);
    count_move(1);
    hanoi(n - 1, aux, from, to);
}

int main(void)
{
    int n;
    if (scanf("%d", &n) != 1) {
        return 0;
    }
    hanoi(n, 'A', 'B', 'C');
    printf("Total moves: %d\n", count_move(0));
    return 0;
}
