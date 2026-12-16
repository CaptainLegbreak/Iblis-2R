struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Object_1406683D0;
void sub_00000001406683D0(Object_1406683D0** ppFirst, Object_1406683D0** ppLast);   // 0x00000001406683D0

// The top bit of each capacity word marks storage the array does not own.
struct Children_0000000140666FD0
{
    Object_1406683D0** ppData;                  // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Children_0000000140666FD0()
    {
        sub_00000001406683D0(ppData, ppData + nCount);
        if (!bNotOwned)
        {
            void* pOld = ppData;
            sub_0000000140BB4BD0()->Free(pOld);
            ppData = nullptr;
        }
    }
};

struct Items_0000000140666FD0
{
    void** ppData;                              // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Items_0000000140666FD0()
    {
        if (!bNotOwned)
        {
            void* pOld = ppData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

extern const char g_000000014173E278[];   // 0x000000014173E278

struct Object_0000000140666FD0
{
    const void* pVtbl;                          // 0x00
    Items_0000000140666FD0 tItems;              // 0x08
    unsigned char aUnknown20[0x58 - 0x20];
    Children_0000000140666FD0 tChildren;        // 0x58

    ~Object_0000000140666FD0();
};

// Destructor: restores the vtable, destroys the owned children and frees their storage, then frees the item storage
// (each only when the array owns it).
// 0x0000000140666FD0
Object_0000000140666FD0::~Object_0000000140666FD0()
{
    pVtbl = g_000000014173E278;
}
