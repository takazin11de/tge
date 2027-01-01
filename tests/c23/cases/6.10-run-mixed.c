#define F(a,b) a %:%: b
#define X 4 %:%: 2
int main(void)<%return X==F(4,2)?42:1;%>
