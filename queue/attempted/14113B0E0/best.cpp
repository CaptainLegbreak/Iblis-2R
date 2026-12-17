struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();virtual void Slot3();virtual void Free(void*);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0
struct Message_141226EB0{char bytes[48];};
void sub_0000000141226EB0(Message_141226EB0*); // 0x141226EB0
union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x14005F1C0
struct Callback_14113B0E0{virtual void Destroy(int);};
struct Slot_14113B0E0{Tagged14005F1C0 tag;char buffer[32];~Slot_14113B0E0(){auto p=tag.bHeap?(Callback_14113B0E0*)(tag.nValue&~1ull):(Callback_14113B0E0*)&tag;if(p){p->Destroy(0);sub_000000014005F1C0(&tag);}}};
struct Member_14113B0E0{Message_141226EB0 message;~Member_14113B0E0(){sub_0000000141226EB0(&message);}};
struct Object_14113B0E0{char prefix[24];Member_14113B0E0 message;Slot_14113B0E0 callback;};
inline void Delete_14113B0E0(void*p){auto a=GetAllocator();if(p)a->Free(p);}
// non-original: inferred member/layout and named engine-delete view; same prior111E010 family.
// 0x14113B0E0
Object_14113B0E0*sub_000000014113B0E0(Object_14113B0E0*p,unsigned flags){p->~Object_14113B0E0();if(flags&1)Delete_14113B0E0(p);return p;}
