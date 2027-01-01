#include <stddef.h>
struct Pair {int n;int *p;};
constexpr struct Pair first={.n=40,.p=nullptr};
constexpr struct Pair second=first;
constexpr auto third=second;
static_assert(third.n==40);
constexpr int *empty={};
constexpr int rest={2};
static_assert(second.n+rest==42);
static auto base=39;
auto address=&base;
auto sample_text="abc";
enum [[maybe_unused]] Color:unsigned char { red [[maybe_unused]]=1, green=2 };
int main(void){
 auto (p)=address;
 _BitInt(6) unsigned n=3;
 constexpr int v={};
 constexpr struct Pair local=second;
 static_assert(local.n==40);
 if(empty!=nullptr||sample_text[1]!='b'||v||green!=2)return 1;
 return *p+n;
}
