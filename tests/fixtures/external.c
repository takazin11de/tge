extern int values[];
int *middle=values+1;
enum Code : unsigned long long { Large=0x100000000ULL, Next };
enum Other { Big=0x100000001ULL };
int tentative[];
static_assert(sizeof(enum Code)==8);
static_assert(Next==Big);
int main(void){
    return *middle+values[0]+tentative[0];
}
