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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct sub_000000014005CBF0_Handle
{
    void* pHandle;                          // 0x00
    void* pUnk08;                           // 0x08
    long long nId;                          // 0x10
};
void sub_000000014005CBF0(sub_000000014005CBF0_Handle* pThis);   // 0x000000014005CBF0

struct Widget;
struct Registry;
void sub_000000014065D5F0(Registry* registry, Widget* target);   // 0x000000014065D5F0

struct Object_140673610;
void sub_0000000140673610(Object_140673610* pThis);   // 0x0000000140673610
struct Member_140673610
{
    unsigned char aData[0x460 - 0x338];
    ~Member_140673610()
    {
        sub_0000000140673610(reinterpret_cast<Object_140673610*>(this));
    }
};
struct Object_0000000140666FD0
{
    const void* pVtbl;                      // 0x000
    unsigned char aUnknown08[0x88 - 0x8];
    Object_0000000140666FD0::~Object_0000000140666FD0();   // 0x0000000140666FD0
};

struct Buffer_1406736F0
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10
    ~Buffer_1406736F0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Slot_1406736F0
{
    sub_000000014005CBF0_Handle tHandle;    // 0x00
    void* a18[2];                           // 0x18
    ~Slot_1406736F0()
    {
        sub_000000014005CBF0(&tHandle);
    }
};

struct Owner_1406736F0
{
    unsigned char pad000[0x160];
    void* pFocus;                           // 0x160
};

struct UI;
extern UI* g_0000000141EF6910;   // 0x0000000141EF6910
extern const void* g_000000014173F088[];   // 0x000000014173F088

struct Panel_1406736F0 : Object_0000000140666FD0
{
    Buffer_1406736F0 tBuffer88;             // 0x088
    unsigned char pad0A0[0x310 - 0xA0];
    Buffer_1406736F0 tBuffer310;            // 0x310
    unsigned char pad328[0x338 - 0x328];
    Member_140673610 tMember338;            // 0x338
    Buffer_1406736F0 tBuffer460;            // 0x460
    unsigned char pad478[0x488 - 0x478];
    Slot_1406736F0 aSlots[4];               // 0x488
    unsigned char pad528[0x550 - 0x528];
    Owner_1406736F0* pOwner;                // 0x550

    ~Panel_1406736F0();
};

// 0x00000001406736F0
Panel_1406736F0::~Panel_1406736F0()
{
    pVtbl = (const void* const*)g_000000014173F088;
    unsigned char* pRoot = *reinterpret_cast<unsigned char**>(reinterpret_cast<unsigned char*>(g_0000000141EF6910) + 0xD0);
    sub_000000014065D5F0(reinterpret_cast<Registry*>(pRoot + 0x180), reinterpret_cast<Widget*>(this));
    sub_000000014065D5F0(reinterpret_cast<Registry*>(pRoot + 0x168), reinterpret_cast<Widget*>(this));
    if (pOwner && pOwner->pFocus == this)
        pOwner->pFocus = nullptr;
}
