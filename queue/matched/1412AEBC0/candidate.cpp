struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140B3AC60(); // 0x140B3AC60
struct Table_1407DA990{char data[32];};
void sub_00000001412AEDC0(Table_1407DA990*); // 0x1412AEDC0
struct Message_141394A90
{
    ~Message_141394A90();   // 0x0000000141394A90
};
extern const char g_000000014164FF38[]; // 0x14164FF38
struct Block_1412AEBC0{void*data;unsigned long long count;long long capacity;void Release(){if(capacity>=0){auto p=data;sub_0000000140B3AC60()->Free(p);data=0;}}};
struct Object_1412AEBC0{const void*vtbl;char base[112];Block_1412AEBC0 first;Table_1407DA990 firstCleanup;Block_1412AEBC0 second;Table_1407DA990 secondCleanup;};
// non-original: inferred destructor-member view, nested cleanup sizes grounded by adjacent offsets.
// 0x1412AEBC0
void sub_00000001412AEBC0(Object_1412AEBC0*p){sub_00000001412AEDC0(&p->secondCleanup);p->second.Release();sub_00000001412AEDC0(&p->firstCleanup);p->first.Release();((Message_141394A90*)(p->base))->~Message_141394A90();p->vtbl=g_000000014164FF38;}

