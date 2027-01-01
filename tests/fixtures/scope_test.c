static int value=9;
int array[3]={1,2,3};
struct Record{int *p;int a[3];};
static struct Record r={.p=&value,.p=nullptr,.a={1,2,3},.a={4}};
int main(void){
 extern int value;
 int n=3;
 { typedef int Row[n]; Row *p=&array;
   if(sizeof *p==12)goto done;
   return 1;
 }
done:
 return r.p==nullptr && !r.a[1] ? value+29+r.a[0]:0;
}
