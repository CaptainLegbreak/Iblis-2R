// A widget's destructor: drops its registrations, clears its owner's back pointer, frees its handles and buffers,
// then runs the base destructor.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct sub_000000014005CC00_Handle
{
    void* pHandle;                          // 0x00
    void* pUnk08;                           // 0x08
    long long nId;                          // 0x10
};
void sub_000000014005CC00(sub_000000014005CC00_Handle* pThis);   // 0x000000014005CC00

struct Widget;
struct Registry;
void sub_00000001405EDC30(Registry* registry, Widget* target);   // 0x00000001405EDC30

struct Object_140603D60;
void sub_0000000140603D60(Object_140603D60* pThis);   // 0x0000000140603D60
struct Member_140603D60
{
    unsigned char aData[0x460 - 0x338];
    ~Member_140603D60()
    {
        sub_0000000140603D60(reinterpret_cast<Object_140603D60*>(this));
    }
};
struct Object_00000001405F7690
{
    const void* pVtbl;                      // 0x000
    unsigned char aUnknown08[0x88 - 0x8];
    Object_00000001405F7690::~Object_00000001405F7690();   // 0x00000001405F7690
};

struct Buffer_140603E40
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
    ~Buffer_140603E40()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Slot_140603E40
{
    sub_000000014005CC00_Handle tHandle;    // 0x00
    void* a18[2];                           // 0x18
    ~Slot_140603E40()
    {
        sub_000000014005CC00(&tHandle);
    }
};

struct Owner_140603E40
{
    unsigned char pad000[0x160];
    void* pFocus;                           // 0x160
};

struct UI;
extern UI* g_0000000141E076A8;   // 0x0000000141E076A8
extern const void* g_00000001416523F8[];   // 0x00000001416523F8

struct Panel_140603E40 : Object_00000001405F7690
{
    Buffer_140603E40 tBuffer88;             // 0x088
    unsigned char pad0A0[0x310 - 0xA0];
    Buffer_140603E40 tBuffer310;            // 0x310
    unsigned char pad328[0x338 - 0x328];
    Member_140603D60 tMember338;            // 0x338
    Buffer_140603E40 tBuffer460;            // 0x460
    unsigned char pad478[0x488 - 0x478];
    Slot_140603E40 aSlots[4];               // 0x488
    unsigned char pad528[0x550 - 0x528];
    Owner_140603E40* pOwner;                // 0x550

    ~Panel_140603E40();
};

// 0x0000000140603E40
Panel_140603E40::~Panel_140603E40()
{
    pVtbl = (const void* const*)g_00000001416523F8;
    unsigned char* pRoot = *reinterpret_cast<unsigned char**>(reinterpret_cast<unsigned char*>(g_0000000141E076A8) + 0xD0);
    sub_00000001405EDC30(reinterpret_cast<Registry*>(pRoot + 0x180), reinterpret_cast<Widget*>(this));
    sub_00000001405EDC30(reinterpret_cast<Registry*>(pRoot + 0x168), reinterpret_cast<Widget*>(this));
    if (pOwner && pOwner->pFocus == this)
        pOwner->pFocus = nullptr;
}
