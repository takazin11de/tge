// GCC/Linux x86-64 interoperability probe. Run only on the matching,
// locally built WCC test image. It must be unstripped and import-free.
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <sys/mman.h>
#include "fixtures/records.h"
#define MS __attribute__((ms_abi,noinline))
#define FN(ret,...) ret (__attribute__((ms_abi)) *)(__VA_ARGS__)
static unsigned char file[2000000],*code;
static size_t length;
static uint32_t get32(size_t off){
    uint32_t n;
    assert(off+4<=length);
    memcpy(&n,file+off,4);
    return n;
}
static void *symbol(const char *name){
    uint32_t start=get32(140),count=get32(144);
    assert(strlen(name)<=8 && count<=4096 && start+18ULL*count<=length);
    for(unsigned i=0;i<count;i++){
        size_t p=start+18*i;
        if(!strncmp((char*)file+p,name,8)){
            uint32_t off=get32(p+8);
            assert(off<get32(400));
            return code+off;
        }
    }
    abort();
}
#include <pthread.h>
#include <unistd.h>
#include <asm/prctl.h>
#include <sys/syscall.h>
static void*template;
static size_t size;
static pthread_barrier_t barrier;
static void*worker(void*arg){
 void*teb[16]={0},*slots[4]={0};
 slots[3]=memcpy(malloc(size),template,size);
 teb[11]=slots;
 unsigned long old=0;
 assert(!syscall(SYS_arch_prctl,ARCH_GET_GS,&old));
 assert(!syscall(SYS_arch_prctl,ARCH_SET_GS,teb));
 pthread_barrier_wait(&barrier);
 int result=((FN(int,void))arg)();
 assert(!syscall(SYS_arch_prctl,ARCH_SET_GS,old));
 assert(result==100042);
 free(slots[3]);return NULL;
}
int main(void){
 FILE*f=fopen("parallel.exe","rb");assert(f);
 length=fread(file,1,sizeof file,f);fclose(f);
 assert(length>512&&get32(128)==0x4550&&!get32(272)&&get32(340)==40);
 uintptr_t base=*(uint64_t*)(file+176);
 size_t n=get32(208);
 unsigned char*b=mmap((void*)base,n,3,MAP_PRIVATE|MAP_ANONYMOUS|MAP_FIXED_NOREPLACE,-1,0);
 assert(b==(void*)base);
 for(int h=392;h<472;h+=40){
  assert(get32(h+12)+get32(h+16)<=n&&get32(h+20)+get32(h+16)<=length);
  memcpy(b+get32(h+12),file+get32(h+20),get32(h+16));
 }
 code=b+4096;assert(!mprotect(code,get32(444)-4096,5));
 uintptr_t*d=(void*)(b+get32(336));
 assert(d[0]>=base&&d[1]>d[0]&&d[1]<=base+n);
 template=(void*)d[0];size=d[1]-d[0];*(unsigned*)d[2]=3;
 pthread_t threads[8];pthread_barrier_init(&barrier,NULL,8);
 for(int i=0;i<8;i++)assert(!pthread_create(&threads[i],NULL,worker,symbol("work")));
 for(int i=0;i<8;i++)pthread_join(threads[i],NULL);
 assert(((FN(int,void))symbol("total"))()==800000);
 puts("8 TLS instances and 800000 increments OK");
}
