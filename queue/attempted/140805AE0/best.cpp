#include <xmmintrin.h>
#include <stdint.h>
// non-original: constructor parameter order preserves snapshot operand lifetimes; all arguments are pure pattern loads.
struct PatternWords_140805AE0 {unsigned int values[7];PatternWords_140805AE0(unsigned int b,unsigned int c,unsigned int a):values{a,b,c,a,b,c,a}{} };
// non-original: explicit SSE spelling of the observed three-word repeating fill and bounded vector tails.
// 0x0000000140805AE0
void sub_0000000140805AE0(unsigned int* dest,const unsigned int* pattern,unsigned int count) {
 unsigned int* end=(unsigned int*)((char*)dest+4ull*(unsigned int)(count*3));
 unsigned int* tailEnd=end;
 if(((uintptr_t)dest&3)==0 && count>=4) {
  PatternWords_140805AE0 words(pattern[1],pattern[2],pattern[0]);unsigned int* values=words.values;unsigned int* cursor=values;
  while(((uintptr_t)dest&15)!=0 && cursor<values+3) {*dest++=*cursor++;}
  __m128 v1=_mm_loadu_ps((const float*)cursor);
  __m128 v2=_mm_shuffle_ps(v1,v1,0x49);
  __m128 v3=_mm_shuffle_ps(v2,v2,0x49);
  end-=12;
  while(dest<=end) {_mm_storeu_ps((float*)dest,v1);_mm_storeu_ps((float*)(dest+4),v2);_mm_storeu_ps((float*)(dest+8),v3);dest+=12;}
  if(dest+4<=tailEnd) {_mm_storeu_ps((float*)dest,v1);dest+=4;v1=v2;
   if(dest+4<=tailEnd) {_mm_storeu_ps((float*)dest,v2);dest+=4;v1=v3;}}
  while(dest<tailEnd) {_mm_store_ss((float*)dest,v1);dest++;v1=_mm_shuffle_ps(v1,v1,0x39);}
 } else if(dest<end) {
  unsigned int a=pattern[0],b=pattern[1],c=pattern[2];
  do{dest[0]=a;dest[1]=b;dest[2]=c;dest+=3;}while(dest<end);
 }
}
