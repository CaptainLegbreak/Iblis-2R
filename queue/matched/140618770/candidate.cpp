// 0x0000000140618770  lane 2r-djd1
// Destructor: resets the vtable, hands the resource at +0x5A0 back to its global pool, frees the array at +0x558,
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

// A growable array of trivially destructible elements; the top bit of the capacity word marks storage it does not own.
struct Array_140618770
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_140618770()
    {
        if (!bNotOwned)
        {
            void* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

extern char g_0000000141653720[];   // 0x0000000141653720

// The pool is a global object reached through its own vtable (the call is not bound to a known override).
struct Pool_140618770;
struct PoolVtbl_140618770
{
    void* apSlots[4];
    void (*Release)(Pool_140618770* pThis, void* pResource);   // slot 0x20
};
struct Pool_140618770
{
    PoolVtbl_140618770* pVtbl;
};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18

// Holds a resource from the global pool and gives it back when destroyed.
struct PoolHandle_140618770
{
    void* pResource;

    ~PoolHandle_140618770()
    {
        if (pResource)
            reinterpret_cast<Pool_140618770*>((char*)&g_0000000141998D18)->pVtbl->Release(reinterpret_cast<Pool_140618770*>((char*)&g_0000000141998D18), pResource);
    }
};

struct Base_140618770
{
    ~Base_140618770();   // 0x0000000140603E40
    const void* pVtbl;                          // 0x000
    char aData[0x550];
};

struct Object_140618770 : Base_140618770
{
    Array_140618770 tArray;                     // 0x558
    char pad570[0x30];
    PoolHandle_140618770 tResource;             // 0x5A0

    ~Object_140618770();
};

// 0x0000000140618770
Object_140618770::~Object_140618770()
{
    pVtbl = g_0000000141653720;
}
