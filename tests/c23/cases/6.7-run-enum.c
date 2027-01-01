enum E:unsigned char{A=255};
int main(void){return (sizeof(enum E)==1&&A==255)?42:1;}
