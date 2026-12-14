#include <stdio.h>

void report_max(int (*p)[4], int rounds) {
    for (int i = 0; i < rounds; i++) {
        int *row = p[i];
        int max = row[0];
        int index = 0;

        for (int j = 1; j < 4; j++) {
            if (row[j] > max) {
                max = row[j];
                index = j;
            }
        }

        printf("第%d轮最高分: %d 评委编号: %d\n", i + 1, max, index + 1);
    }
}

int main(){
    int scores[3][4]={
    {82, 95, 88, 90},
    {91, 86, 91, 77},
    {78, 83, 85, 94}};

    report_max(scores, 3);
    return 0;
}