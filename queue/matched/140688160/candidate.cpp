// 0x0000000140688160  lane 2r-djd1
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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

// A growable array of trivially destructible elements; the top bit of the capacity word marks storage it does not own.
struct Array_140688160
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_140688160()
    {
        if (!bNotOwned)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

extern char g_00000001417403A8[];   // 0x00000001417403A8

// The pool is a global object reached through its own vtable (the call is not bound to a known override).
struct Pool_140688160;
struct PoolVtbl_140688160
{
    void* apSlots[4];
    void (*Release)(Pool_140688160* pThis, void* pResource);   // slot 0x20
};
struct Pool_140688160
{
    PoolVtbl_140688160* pVtbl;
};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18

// Holds a resource from the global pool and gives it back when destroyed.
struct PoolHandle_140688160
{
    void* pResource;

    ~PoolHandle_140688160()
    {
        if (pResource)
            reinterpret_cast<Pool_140688160*>((char*)&g_0000000141A87F18)->pVtbl->Release(reinterpret_cast<Pool_140688160*>((char*)&g_0000000141A87F18), pResource);
    }
};

struct Base_140688160
{
    ~Base_140688160();   // 0x00000001406736F0
    const void* pVtbl;                          // 0x000
    char aData[0x550];
};

struct Object_140688160 : Base_140688160
{
    Array_140688160 tArray;                     // 0x558
    char pad570[0x30];
    PoolHandle_140688160 tResource;             // 0x5A0

    ~Object_140688160();
};

// 0x0000000140688160
Object_140688160::~Object_140688160()
{
    pVtbl = g_00000001417403A8;
}
