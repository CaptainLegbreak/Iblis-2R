// Clears a record: drops the shared object it holds and puts every field back to its empty value.
struct Shared_0000000140614050;
struct SharedRef_0000000140614050
{
    Shared_0000000140614050* pShared;       // 0x00
};
void sub_000000014061D0E0(SharedRef_0000000140614050* pRef, Shared_0000000140614050* pShared);   // 0x000000014061D0E0
extern void* g_0000000142621E20;   // 0x0000000142621E20

struct Value_14104EE30
{
    SharedRef_0000000140614050 tRef;        // 0x00
    void* p08;                              // 0x08
    char aPad10[0x2F];
    unsigned char b3F;                      // 0x3F
    void* pDefault;                         // 0x40
    int nCount;                             // 0x48
    int n4C;                                // 0x4C
    unsigned char bState;                   // 0x50

    __forceinline void Clear()
    {
        sub_000000014061D0E0(&tRef, nullptr);
        p08 = nullptr;
        pDefault = g_0000000142621E20;
        b3F = 0;
        nCount = 0;
        bState = 0;
    }
};

struct Record_14104EE30
{
    void* p00;                              // 0x00
    Value_14104EE30 tValue;                 // 0x08
    void* aSlots[4];                         // 0x60

    void Clear();
};

// 0x000000014104EE30
void Record_14104EE30::Clear()
{
    tValue.Clear();
    for (int i = 0; i < 4; ++i)
        aSlots[i] = nullptr;
}
