#define F(x,...) x __VA_OPT__(+ __VA_ARGS__)
#define X (F(20)+F(20,2))
int main(void){return X;}
