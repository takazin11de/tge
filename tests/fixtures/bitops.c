#include <stdint.h>
#include <stdckdint.h>
#include <stdbit.h>
int main(void){
    uint32_t v=40;
    uint8_t a=255;
    if(!ckd_add(&a,a,1) || a!=0)return 1;
    int n;
    if(ckd_mul(&n,-7,6) || n!=-42)return 2;
    uint64_t b=UINT64_MAX;
    if(!ckd_mul(&b,b,b)||b!=1)return 3;
    if(stdc_bit_width(v)!=6 || stdc_bit_floor(v)!=32 || stdc_bit_ceil(v)!=64)return 4;
    if(stdc_trailing_zeros(v)!=3 || stdc_leading_zeros(v)!=26)return 5;
    if(stdc_first_leading_one(v)!=27 || stdc_count_zeros(v)!=30)return 6;
    return v+stdc_count_ones(v);
}
