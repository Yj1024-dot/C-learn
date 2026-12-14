#include <stdio.h>
#include <math.h>
#ifndef M_PI
#define M_PI 3.14
#endif

struct Shape{
    double (*area)(void *);
    double (*perimeter)(void *);
};

struct Rectangle{
    struct Shape shape;
    double width;
    double height;
};

struct Circle{
    struct Shape shape;
    double radius;
};

struct Triangle{
    struct Shape shape;
    double a, b, c;
};

double rectangleArea(void *shape);

double rectanglePerimeter(void *shape);

double circleArea(void *shape);

double circlePerimeter(void *shape);

double triangleArea(void *shape);

double trianglePerimeter(void *shape);

int main () {
    int choice;
    double width, height, radius, a, b, c;
    printf("选择图形:\n1. 矩形:\n2. 圆形:\n3. 三角形:\n请输入选择: ");
    scanf("%d", &choice);
    if(choice == 1) {
        printf("请输入矩形的宽度: ");
        scanf("%lf", &width);
        printf("请输入矩形的长度: ");
        scanf("%lf", &height);

        struct Rectangle rect;
        rect.shape.area = rectangleArea;
        rect.shape.perimeter = rectanglePerimeter;
        rect.width = width;
        rect.height = height;
        printf("矩形的面积是:%.2f\n",rect.shape.area(&rect));
        printf("矩形的周长是:%.2f\n", rect.shape.perimeter(&rect));
    }else if(choice == 2){
        printf("请输入圆形的半径: ");
        scanf("%lf", &radius);

        struct Circle circ;
        circ.shape.area = circleArea;
        circ.shape.perimeter = circlePerimeter;
        circ.radius = radius;

        printf("圆形的面积是: %.2f\n", circ.shape.area(&circ));
        printf("圆形的周长是: %.2f\n", circ.shape.perimeter(&circ));
    } else if (choice == 3) {
        printf("请输入三角形的三边: a, b, c");
        scanf("%lf %lf %lf", &a, &b, &c);
        struct Triangle tri;
        tri.shape.area = triangleArea;
        tri.shape.perimeter = trianglePerimeter;
        tri.a = a;
        tri.b = b;
        tri.c = c;
        printf("三角形的面积是: %.2f\n", tri.shape.area(&tri));
        printf("三角形的周长是: %.2f\n", tri.shape.perimeter(&tri));
    } else {
        printf("无效的选择。\n");
    }
    return 0;
}

double rectangleArea(void *shape){
    struct Rectangle *rect = (struct Rectangle *)shape;
    return rect->width * rect->height;
}

double rectanglePerimeter(void *shape){
    struct Rectangle *rect = (struct Rectangle *)shape;
    return 2 * (rect->width + rect->height);
}

double circleArea(void *shape){
    struct Circle *cir = (struct Circle *)shape;
    return M_PI * cir->radius * cir->radius;
}

double circlePerimeter(void *shape){
    struct Circle *cir = (struct Circle *)shape;
    return 2 * M_PI * cir->radius;
}

double triangleArea(void *shape){
    double d, p;
    double S;
    struct Triangle *tri = (struct Triangle *)shape;
    p = (tri->a + tri->b + tri->c) / 2;
    d = p * (p - tri->a) * (p - tri->b) * (p - tri->c);
    S = d >= 0 ? sqrt(d) : 0;
    return S;
}

double trianglePerimeter(void *shape){
    struct Triangle *tri = (struct Triangle *)shape;
    return tri->a + tri->b +tri->c;
}