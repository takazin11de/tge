enum Small : unsigned char { MAX_SMALL = 255 };
static char text[] = {"a" "b",};
static unsigned short wide[] = {u"日本"};
static int values[] = {[2]=40,2};
static int *last = &values[3];
static int chosen = 1 ? 42 : (1,0);
static_assert(sizeof(text)==3 && sizeof(wide)==6);
static_assert(_Generic(+(enum Small)0,int:1,default:0));
int main(void){
 volatile enum Small e=MAX_SMALL;
 volatile unsigned short s=65535;
 volatile signed char c=-1;
 char local[4]={"ok"};
 if(+e+1!=256 || s+1!=65536 || c+1!=0) return 1;
 if((unsigned char)c!=255 || (bool)s!=true) return 2;
 if(text[1]!='b' || text[2] || wide[0]!=0x65e5 || wide[2]) return 3;
 if(local[1]!='k' || local[2] || local[3]) return 4;
 if(values[0] || values[1] || values[2]+*last!=chosen) return 5;
 return 0;
}
