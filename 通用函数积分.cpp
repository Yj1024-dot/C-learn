#include <stdio.h>
#include <math.h>

double f_linear(double x){
    return x;
}

double f_square(double x){
    return x * x;
}

double f_sin(double x){
    return sin(x);
}

double integrate(double (*func)(double), double x1, double x2, int n) {
    double delta_x = (x2 - x1) / n;
    double sum = 0.5 * (func(x1) + func(x2));
    for (int i = 1; i < n; i++){
        sum += func(x1 + i * delta_x);
    }
    return sum * delta_x;
}

int main(){
    int n = 10000;

    printf("===== 数值积分 (梯形法则, n=%d) =====\n\n", n);

    double r1 = integrate(f_linear, 0.0, 1.0, n);
    printf("f(x) = x      在 [0, 1] 上积分\n");
    printf("  计算结果: %.8f\n", r1);
    printf("  理论值  : 0.50000000\n\n");

    double r2 = integrate(f_square, 0.0, 1.0, n);
    printf("f(x) = x^2    在 [0, 1] 上积分\n");
    printf("  计算结果: %.8f\n", r2);
    printf("  理论值  : 0.33333333\n\n");

    double r3 = integrate(f_sin, 0.0, 3.14159265358979323846, n);
    printf("f(x) = sin(x) 在 [0, pi] 上积分\n");
    printf("  计算结果: %.8f\n", r3);
    printf("  理论值  : 2.00000000\n\n");

    return 0;
}
