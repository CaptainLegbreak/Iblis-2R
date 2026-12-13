// 0x00000001406AE990  lane 2r-djd1
// Resets an optional value at +0x00 (engaged flag at +0x78): destroys its arrays and inner optional, then clears the flag.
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
struct Array_1406AE990
{
    void* pData;                                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~Array_1406AE990()
    {
        if (!bNotOwned)
        {
            void* pOld = pData;
            sub_0000000140BB4BD0()->Free(pOld);
        }
    }
};

// A small optional whose destructor clears its engaged flag.
struct OptionalByte_1406AE990
{
    unsigned char nValue;                       // 0x00
    bool bEngaged;                              // 0x01

    ~OptionalByte_1406AE990()
    {
        bEngaged = false;
    }
};

struct Value_1406AE990
{
    Array_1406AE990 tFirst;                     // 0x00
    char pad18[0x18];
    OptionalByte_1406AE990 tOption;             // 0x30
    char pad32[6];
    Array_1406AE990 tSecond;                    // 0x38
    char pad50[0x28];
};

struct Optional_1406AE990
{
    union
    {
        Value_1406AE990 tValue;                 // 0x00
    };
    bool bEngaged;                              // 0x78

    void Reset();
};

// 0x00000001406AE990
void Optional_1406AE990::Reset()
{
    if (bEngaged)
        tValue.~Value_1406AE990();
    bEngaged = false;
}
