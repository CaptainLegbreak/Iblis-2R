struct Unknown_14074CA20{void*p0;void*p8;};
int Size(Unknown_14074CA20**); // 0x140A6CFB0
union Flags_1411AE1E0{unsigned nValue;struct Bits{unsigned bFirst:1,bSecond:1,bThird:1,nRest:29;}bits;};
struct Message_1412BC6E0{void*vtbl;mutable Unknown_14074CA20*unknown;Flags_1411AE1E0 flags;mutable unsigned cached;void*first;void**entries;int count;void*Get(int i)const{return entries[i];}unsigned sub_00000001412BC6E0()const;};
extern Message_1412BC6E0*const g_0000000141E10538; // 0x141E10538
// iblis: differs the same default message instance; this unit reads its fields, the other units only delete it through its base view
int sub_000000014118E1C0(void*); // 0x14118E1C0
struct Element_1411C4020;
int sub_00000001411ACCC0(Element_1411C4020*); // 0x1411ACCC0
// non-original: volatile flagword snapshot preserves native DWORD load; inferred generated-message optional/repeated children, shape grounded in verified1411ED540.
// 0x1412BC6E0
unsigned Message_1412BC6E0::sub_00000001412BC6E0()const{auto p=this;unsigned size=0;unsigned bits=*static_cast<const volatile unsigned*>(&p->flags.nValue);if((bool)(unsigned char)bits & (bool)(bits&1)){size=1+sub_000000014118E1C0(p->first?p->first:g_0000000141E10538->first);}size+=p->count;for(int i=0;i<p->count;++i)size+=sub_00000001411ACCC0((Element_1411C4020*)p->Get(i));if(p->unknown&&p->unknown->p8)size+=Size(&p->unknown);p->cached=size;return size;}






