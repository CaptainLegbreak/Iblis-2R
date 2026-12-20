struct Unknown_14074CA20{void*p0;void*p8;};
int Size(Unknown_14074CA20**); // 0x140A6CFB0
union Flags_1411AE1E0{unsigned nValue;struct Bits{unsigned bFirst:1,bSecond:1,bThird:1,nRest:29;}bits;};
struct Message_1411954A0{void*vtbl;mutable Unknown_14074CA20*unknown;Flags_1411AE1E0 flags;mutable int cached;void*first;void**entries;int count;void*Get(int i)const{return entries[i];}__declspec(noinline) int ByteSize()const;};
struct Message141195680{void*pVTable;void*pMetadata;unsigned nHasBits;int nCached;void*pFirst;};
extern Message141195680* g_0000000141E0F950; // 0x141E0F950
int sub_000000014118F2C0(void*); // 0x14118F2C0
int sub_0000000141196C00(void*); // 0x141196C00
// non-original: volatile flagword snapshot preserves native DWORD load; inferred generated-message optional/repeated children, shape grounded in verified1411ED540.
// 0x1411954A0
int Message_1411954A0::ByteSize()const{auto p=this;int size=0;unsigned bits=*static_cast<const volatile unsigned*>(&p->flags.nValue);if((bool)(unsigned char)bits & (bool)(bits&1)){size=1+sub_000000014118F2C0(p->first?p->first:g_0000000141E0F950->pFirst);}size+=p->count;for(int i=0;i<p->count;++i)size+=sub_0000000141196C00(p->Get(i));if(p->unknown&&p->unknown->p8)size+=Size(&p->unknown);p->cached=size;return size;}









