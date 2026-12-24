struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00*sub_0000000140B3AC60(); // 0x140B3AC60
struct Member_1412AEDC0{char data[32];};
void sub_00000001412AEDC0(Member_1412AEDC0*); // 0x1412AEDC0
struct Message_141393CA0;
void sub_0000000141393CA0(Message_141393CA0* pMessage);   // 0x0000000141393CA0
extern const char g_0000000141670118[]; // 0x141670118
struct Block_1412AEC60{void*data;unsigned long long count;long long capacity;void Release(){if(capacity>=0){auto p=data;sub_0000000140B3AC60()->Free(p);data=0;}}};
struct Object_1412AEC60{const void*vtbl;char base[136];Block_1412AEC60 first;Member_1412AEDC0 firstCleanup;Block_1412AEC60 second;Member_1412AEDC0 secondCleanup;};
// non-original: inferred destructor-member view, nested cleanup sizes grounded by adjacent offsets.
// 0x1412AEC60
void sub_00000001412AEC60(Object_1412AEC60*p){sub_00000001412AEDC0(&p->secondCleanup);p->second.Release();sub_00000001412AEDC0(&p->firstCleanup);p->first.Release();sub_0000000141393CA0((Message_141393CA0*)p->base);p->vtbl=g_0000000141670118;}

