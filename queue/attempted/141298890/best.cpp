#include <intrin.h>
struct String_1400357E0{char*pData;unsigned long long nSize,nCapacity;char aBuffer[16];};
void sub_000000014005CDB0(String_1400357E0*,const char*,unsigned long long); // 0x000000014005CDB0
struct View_131EE40{const char*data;unsigned long long size;};
struct Text_131EE40:String_1400357E0{Text_131EE40(const View_131EE40&v){sub_000000014005CDB0(this,v.data,v.size);}};
struct Hash_131EE40{unsigned long long buckets;void*data;unsigned long long count;float maxLoad;Hash_131EE40(){}};
struct EmptyText_131EE40:String_1400357E0{EmptyText_131EE40(){}};
struct Callback_131EE40{unsigned long long tag,a,b,c,d;Callback_131EE40(){}};
extern const char g_000000014170A5C8[]; // 0x000000014170A5C8
// Non-original inferred owner constructor with actual four String subobjects, hash header, inline string and two empty40-byte callable slots. Each stored field/extent follows observed operations; no fabricated payload/padding initialization.
#pragma pack(push,4)
struct Word_131EE40{unsigned long long value;};
#pragma pack(pop)
struct Owner_131EE40{const void*table;Text_131EE40 first,second,third,fourth;int kind;Word_131EE40 zero;void*body0,*body1,*body2,*body3;Hash_131EE40 hash;EmptyText_131EE40 name;unsigned int enabled;Callback_131EE40 callback1,callback2;Owner_131EE40(const View_131EE40&,const View_131EE40&,const View_131EE40&,const View_131EE40&,int);};
// non-original: deferred typed subobjects are fully initialized through a qualified publication view in the observed field order. Packed4 Word models the actual unaligned8-byte zero atAC; ordinary member alignment accounts for the untouchedB4 gap. No extra field uses or writes.
// 0x0000000141298890
Owner_131EE40::Owner_131EE40(const View_131EE40&a,const View_131EE40&b,const View_131EE40&c,const View_131EE40&d,int n):table(g_000000014170A5C8),first(a),second(b),third(c),fourth(d){auto p=static_cast<volatile Owner_131EE40*>(this);p->kind=n;p->zero.value=0;p->name.pData=name.aBuffer;p->hash.buckets=8;p->hash.count=0;p->hash.data=nullptr;p->hash.maxLoad=1.f;p->name.nSize=0;p->name.nCapacity=0x800000000000000fULL;p->name.aBuffer[0]=0;p->enabled=1;p->callback1.a=0;p->callback1.b=0;p->callback1.c=0;p->callback1.d=0;p->callback1.tag=1;p->callback2.a=0;p->callback2.b=0;p->callback2.c=0;p->callback2.d=0;
// non-original: compiler-only publication boundary before publishing the second empty callable tag.
_ReadWriteBarrier();p->callback2.tag=1;p->body0=nullptr;p->body1=nullptr;p->body2=nullptr;p->body3=nullptr;}

