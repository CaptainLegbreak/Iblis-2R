struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140BB4BD0(); // 0x140BB4BD0
struct Table_14084BAD0{char data[32];};
void sub_0000000141335840(Table_14084BAD0*); // 0x141335840
struct Message_1414238B0
{
    ~Message_1414238B0();   // 0x00000001414238B0
};
extern const char g_000000014173CBA8[]; // 0x14173CBA8
struct Block_141335640{void*data;unsigned long long count;long long capacity;void Release(){if(capacity>=0){auto p=data;sub_0000000140BB4BD0()->Free(p);data=0;}}};
struct Object_141335640{const void*vtbl;char base[112];Block_141335640 first;Table_14084BAD0 firstCleanup;Block_141335640 second;Table_14084BAD0 secondCleanup;};
// non-original: inferred destructor-member view, nested cleanup sizes grounded by adjacent offsets.
// 0x141335640
void sub_0000000141335640(Object_141335640*p){sub_0000000141335840(&p->secondCleanup);p->second.Release();sub_0000000141335840(&p->firstCleanup);p->first.Release();((Message_1414238B0*)(p->base))->~Message_1414238B0();p->vtbl=g_000000014173CBA8;}

