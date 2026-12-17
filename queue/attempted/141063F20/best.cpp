#include <intrin.h>
// non-original: compiler boundary preserves two observed flag guards; explicit result-storage view and volatile success publication preserve observed memory order and distinct result paths.
struct Header_141063F20{int tag;int pad;union{unsigned*heap;char storage[32];};};struct Value_141063F20{unsigned long long base;Header_141063F20 header;int pad30;unsigned owner;};struct Range_141063F20{unsigned offset,size;};struct View_141063F20{char*p;unsigned owner,size;};
void sub_00000001410CC2F0(Header_141063F20*,Range_141063F20*); // 0x00000001410CC2F0
inline unsigned* Data_141063F20(Value_141063F20*v){return v->header.tag<0?v->header.heap:reinterpret_cast<unsigned*>((reinterpret_cast<unsigned long long>(v->header.storage)+3)&~3ull);}
inline unsigned Kind_141063F20(unsigned f){return f&3;}inline unsigned Storage_141063F20(unsigned f){return f&0x1c;}
// 0x0000000141063F20
View_141063F20* sub_0000000141063F20(View_141063F20*out,Value_141063F20*v,unsigned index){unsigned owner=v->owner;if(owner){unsigned f=Data_141063F20(v)[index];if(Kind_141063F20(f)==3){_ReadWriteBarrier();if(Storage_141063F20(f)==0x1c){Range_141063F20 range;sub_00000001410CC2F0(&v->header,&range);auto p=reinterpret_cast<char*>(*static_cast<const volatile unsigned long long*>(&v->base)&~15ull)+*static_cast<const volatile unsigned*>(&range.offset);*static_cast<volatile unsigned*>(&out->owner)=owner;out->size=*static_cast<const volatile unsigned*>(&range.size);reinterpret_cast<char*volatile&>(out->p)=p;return out;}}}out->p=nullptr;out->owner=0;out->size=0;return out;}



