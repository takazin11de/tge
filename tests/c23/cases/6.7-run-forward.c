enum E:unsigned short;enum E:unsigned short{A=5};
int main(void){return (sizeof(enum E)==2)?42:1;}
