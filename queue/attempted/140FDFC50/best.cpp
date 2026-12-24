#include <intrin.h>
// non-original: compiler boundary preserves two observed flag guards; explicit result-storage view and volatile success publication preserve observed memory order and distinct result paths.
struct Header_140FDFC50{int tag;int pad;union{unsigned*heap;char storage[32];};};struct Value_140FDFC50{unsigned long long base;Header_140FDFC50 header;int pad30;unsigned owner;};struct Range_140FDFC50{unsigned offset,size;};struct View_140FDFC50{char*p;unsigned owner,size;};
void sub_0000000141048020(Header_140FDFC50*,Range_140FDFC50*); // 0x0000000141048020
inline unsigned* Data_140FDFC50(Value_140FDFC50*v){return v->header.tag<0?v->header.heap:reinterpret_cast<unsigned*>((reinterpret_cast<unsigned long long>(v->header.storage)+3)&~3ull);}
inline unsigned Kind_140FDFC50(unsigned f){return f&3;}inline unsigned Storage_140FDFC50(unsigned f){return f&0x1c;}
// 0x0000000140FDFC50
View_140FDFC50* sub_0000000140FDFC50(View_140FDFC50*out,Value_140FDFC50*v,unsigned index){unsigned owner=v->owner;if(owner){unsigned f=Data_140FDFC50(v)[index];if(Kind_140FDFC50(f)==3){_ReadWriteBarrier();if(Storage_140FDFC50(f)==0x1c){Range_140FDFC50 range;sub_0000000141048020(&v->header,&range);auto p=reinterpret_cast<char*>(*static_cast<const volatile unsigned long long*>(&v->base)&~15ull)+*static_cast<const volatile unsigned*>(&range.offset);*static_cast<volatile unsigned*>(&out->owner)=owner;out->size=*static_cast<const volatile unsigned*>(&range.size);reinterpret_cast<char*volatile&>(out->p)=p;return out;}}}out->p=nullptr;out->owner=0;out->size=0;return out;}



