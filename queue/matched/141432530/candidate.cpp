#include <cstring>
struct ProtoString_1413B9650;
extern ProtoString_1413B9650*g_0000000141DEAF58; // 0x141DEAF58
struct String_14074CA20{char*pData;unsigned long long nSize;void Clear(){pData[0]=0;nSize=0;}};
struct Text_141432530{char*pData;unsigned long long nSize,nCapacity;char local[16];void Clear(){pData[0]=0;nSize=0;}};
struct Message_141432530{void*vtbl;Text_141432530 text;unsigned flags,cached;String_14074CA20*first,*second,*third,*fourth;unsigned long long value;bool HasBit(int n)const{return(flags>>n)&1;}};
// non-original: inferred generated clear members; canonical empty-string pointer uses only common data/size view.
// 0x141432530
void sub_0000000141432530(Message_141432530*p){if(p->flags&0x3f){auto empty=reinterpret_cast<String_14074CA20*>(g_0000000141DEAF58);memset(&p->value,0,sizeof p->value);if(p->HasBit(0)&&p->first!=empty)p->first->Clear();if(p->HasBit(1)&&p->second!=empty)p->second->Clear();if(p->HasBit(2)&&p->third!=empty)p->third->Clear();if(p->HasBit(3)&&p->fourth!=empty)p->fourth->Clear();}memset(&p->flags,0,sizeof p->flags);p->text.Clear();}

