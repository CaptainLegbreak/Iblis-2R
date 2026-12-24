#include <cstring>
struct ProtoString_14132B2C0;
extern ProtoString_14132B2C0*g_0000000141CFBD30; // 0x141CFBD30
struct String_1406DCD20{char*pData;unsigned long long nSize;void Clear(){pData[0]=0;nSize=0;}};
struct Text_1413A3700{char*pData;unsigned long long nSize,nCapacity;char local[16];void Clear(){pData[0]=0;nSize=0;}};
struct Message_1413A3700{void*vtbl;Text_1413A3700 text;unsigned flags,cached;String_1406DCD20*first,*second,*third,*fourth;unsigned long long value;bool HasBit(int n)const{return(flags>>n)&1;}};
// non-original: inferred generated clear members; canonical empty-string pointer uses only common data/size view.
// 0x1413A3700
void sub_00000001413A3700(Message_1413A3700*p){if(p->flags&0x3f){auto empty=reinterpret_cast<String_1406DCD20*>(g_0000000141CFBD30);memset(&p->value,0,sizeof p->value);if(p->HasBit(0)&&p->first!=empty)p->first->Clear();if(p->HasBit(1)&&p->second!=empty)p->second->Clear();if(p->HasBit(2)&&p->third!=empty)p->third->Clear();if(p->HasBit(3)&&p->fourth!=empty)p->fourth->Clear();}memset(&p->flags,0,sizeof p->flags);p->text.Clear();}

