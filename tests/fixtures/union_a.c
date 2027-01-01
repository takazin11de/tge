union Data{int i;unsigned u;};
int use(union Data d);
int main(void){union Data d={.i=42};return use(d);}
