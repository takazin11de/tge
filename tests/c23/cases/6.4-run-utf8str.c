
int main(void){return (_Generic(&u8"a"[0],unsigned char*:1,default:0))?42:1;}
