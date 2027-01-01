typedef struct {int x,y;} Point;
int main(void){
    Point a = { .y=9, .x=5 };
    Point b = a;
    a=(Point){7,2};
    alignas(16) int x[4] = {};
    if((unsigned long long)&x % 16 != 0) return 3;
    return (a.x+a.y)*b.x - 3;
}
