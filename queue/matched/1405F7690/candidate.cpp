struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Object_1405F8A90;
void sub_00000001405F8A90(Object_1405F8A90** ppFirst, Object_1405F8A90** ppLast);   // 0x00000001405F8A90

// The top bit of each capacity word marks storage the array does not own.
struct Children_00000001405F7690
{
    Object_1405F8A90** ppData;                  // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Children_00000001405F7690()
    {
        sub_00000001405F8A90(ppData, ppData + nCount);
        if (!bNotOwned)
        {
            void* pOld = ppData;
            sub_0000000140B3AC60()->Free(pOld);
            ppData = nullptr;
        }
    }
};

struct Items_00000001405F7690
{
    void** ppData;                              // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Items_00000001405F7690()
    {
        if (!bNotOwned)
        {
            void* pOld = ppData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};

extern const char g_00000001416515F0[];   // 0x00000001416515F0

struct Object_00000001405F7690
{
    const void* pVtbl;                          // 0x00
    Items_00000001405F7690 tItems;              // 0x08
    unsigned char aUnknown20[0x58 - 0x20];
    Children_00000001405F7690 tChildren;        // 0x58

    ~Object_00000001405F7690();
};

// Destructor: restores the vtable, destroys the owned children and frees their storage, then frees the item storage
// (each only when the array owns it).
// 0x00000001405F7690
Object_00000001405F7690::~Object_00000001405F7690()
{
    pVtbl = g_00000001416515F0;
}
