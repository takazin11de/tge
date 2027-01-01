static int x;
static void step(void){x++;}
int main(void){
 int k=1;
 k?step():(void)(x+=10);
 k=0;
 k?(void)(x+=20):step();
 1?(void)(x+=40):step();
 0?step():(void)0;
 return x;
}
