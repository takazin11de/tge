
int main(void){int x=0;switch(1){case 1:x++;[[fallthrough]];case 2:x++;}return (x==2)?42:1;}
