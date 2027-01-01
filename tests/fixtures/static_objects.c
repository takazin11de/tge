struct Row { char first, second, tail[3]; };
static struct Row row;
static long zero=(char *)&row.first-(char *)&row;
static short gap=row.tail-&row.second;
static int data[6]={0,1,2,3,4,5};
static long long forward=&data[5]-&data[1];
static long long backward=data-(data+3);
static int *cursor=data+4;
static const signed char bias=-2;
const double factor=1.5;
static double values[]={bias, 1+(double)bias, factor*bias};
static int *ptr=1?&data[2]:&data[0];
int main(void){
 static const int local=40;
 static double answer=local-bias;
 if(zero || gap!=1 || forward!=4 || backward!=-3)return 1;
 if(*cursor!=4 || *ptr!=2)return 2;
 if(values[0]!=-2 || values[1]!=-1 || values[2]!=-3)return 3;
 return (int)answer;
}
