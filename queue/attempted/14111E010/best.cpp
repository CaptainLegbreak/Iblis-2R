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
// Protobuf-style message destructor: the default instance owns no sub-messages, any other instance deletes both.
extern const char g_00000001417E4498[];   // 0x00000001417E4498
extern const char g_000000014176C5F0[];   // 0x000000014176C5F0
void sub_0000000140A7CCF0(void* pMetadata);   // 0x0000000140A7CCF0

struct SubMessage_141240880
{
    virtual void DeletingDestructor(unsigned int nFlags);
};

struct Message_141240880
{
    const void* pVtbl;                       // 0x00
    void* pMetadata;                         // 0x08
    char _unk0x10[0x8];
    SubMessage_141240880* pFirst;                 // 0x18
    SubMessage_141240880* pSecond;                // 0x20
};
extern Message_141240880* g_0000000141E10030;   // 0x0000000141E10030

// Full independently matched message destructor source retained for LTCG model.
static __declspec(noinline) void sub_0000000141240880(Message_141240880* pThis)
{
    // non-original: the class's vtable store, written once per branch so it stays after the default-instance check
    if (pThis != g_0000000141E10030)
    {
        pThis->pVtbl = g_00000001417E4498;
        if (pThis->pFirst)
            pThis->pFirst->DeletingDestructor(1);
        if (pThis->pSecond)
            pThis->pSecond->DeletingDestructor(1);
    }
    else
        pThis->pVtbl = g_00000001417E4498;
    sub_0000000140A7CCF0(&pThis->pMetadata);
    pThis->pVtbl = g_000000014176C5F0;
}

union Tagged14005F1C0{unsigned char bHeap:1;unsigned long long nValue;};
void sub_000000014005F1C0(Tagged14005F1C0*); // 0x14005F1C0
struct Callback_14111E010{virtual void Destroy(int);};
struct CallbackSlot_14111E010{Tagged14005F1C0 tag;char buffer[32];~CallbackSlot_14111E010(){auto p=tag.bHeap?(Callback_14111E010*)(tag.nValue&~1ull):(Callback_14111E010*)&tag;if(p){p->Destroy(0);sub_000000014005F1C0(&tag);}}};
struct MessageMember_14111E010{Message_141240880 message;~MessageMember_14111E010(){sub_0000000141240880(&message);}};
struct Object_14111E010{void*vtbl;MessageMember_14111E010 message;CallbackSlot_14111E010 callback;};
inline void Delete_14111E010(void*p){auto a=GetAllocator();if(p)a->Free(p);}
// non-original: inferred protobuf-message/callable members and named engine-delete adapter.
// 0x14111E010
Object_14111E010*sub_000000014111E010(Object_14111E010*p,unsigned flags){p->~Object_14111E010();if(flags&1)Delete_14111E010(p);return p;}

