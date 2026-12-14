#include <stdio.h>

void reverse(int *array, int length)
{
    int *left = array;              // 指向首元素
    int *right = array + length - 1; // 指向末元素

    while (left < right)
    {
        int temp = *left;
        *left = *right;
        *right = temp;
        left++;
        right--;
    }
}


int main(void)
{
    int arr[] = {1,2,3,4,5};
    int length = (int)(sizeof(arr) / sizeof(arr[0]));


    reverse(arr, length);

    for (int i = 0; i < length; i++)
    {
        printf("%d",arr[i]);
    }
    printf("\n");
}