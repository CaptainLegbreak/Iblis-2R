// 0x00000001406B68B0  lane 2r-djd1
// Destructor: resets the vtable, frees the arrays at +0x360 and +0x58, then destroys the member at +0x18.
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
struct Array_1406B68B0
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_1406B68B0()
    {
        if (!bNotOwned)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

extern const char g_0000000141745118[];   // 0x0000000141745118

struct Member_1406B68B0
{
    ~Member_1406B68B0();   // 0x000000014008DC40
    char aData[0x40];
};

struct Object_1406B68B0
{
    const void* pVtbl;                          // 0x000
    void* p08;                                  // 0x008
    void* p10;                                  // 0x010
    Member_1406B68B0 tMember;                   // 0x018
    Array_1406B68B0 tFirst;                     // 0x058
    char pad070[0x2F0];
    Array_1406B68B0 tSecond;                    // 0x360

    ~Object_1406B68B0();
};

// 0x00000001406B68B0
Object_1406B68B0::~Object_1406B68B0()
{
    pVtbl = g_0000000141745118;
}
