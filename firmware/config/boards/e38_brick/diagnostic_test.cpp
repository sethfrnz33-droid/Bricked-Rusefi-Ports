#include <cassert>
#include <cstdint>
#include <cstdio>
#include <cstring>
extern "C" {
void e38_lab_main();
extern volatile uint32_t lab_result, lab_initialized, lab_zero[4];
void *lab_memcpy(void*,const void*,size_t);
void *lab_memset(void*,int,size_t);
}
int main(){
    e38_lab_main(); assert(lab_result==63);
    lab_initialized=0; e38_lab_main(); assert(lab_result==62);
    lab_initialized=0x45333833u; lab_zero[2]=1; e38_lab_main(); assert(lab_result==62);
    for(unsigned n=0;n<=256;++n){
        unsigned char src[258], dst[258];
        for(unsigned i=0;i<258;++i)src[i]=static_cast<unsigned char>(i*7);
        std::memset(dst,0x77,sizeof dst);
        assert(lab_memcpy(dst+1,src+1,n)==dst+1);
        assert(std::memcmp(dst+1,src+1,n)==0&&dst[0]==0x77&&dst[n+1]==0x77);
        assert(lab_memset(dst+1,0x123,n)==dst+1);
        for(unsigned i=1;i<=n;++i)assert(dst[i]==0x23);
        assert(dst[0]==0x77&&dst[n+1]==0x77);
    }
    puts("six diagnostic checks, two negative startup fixtures and 257 memory-helper cases passed");
}
