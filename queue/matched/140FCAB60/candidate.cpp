// Clears a record: drops the shared object it holds and puts every field back to its empty value.
struct Shared_00000001405A5060;
struct SharedRef_00000001405A5060
{
    Shared_00000001405A5060* pShared;       // 0x00
};
void sub_00000001405AD780(SharedRef_00000001405A5060* pRef, Shared_00000001405A5060* pShared);   // 0x00000001405AD780
extern void* g_00000001425322C0;   // 0x00000001425322C0

struct Value_140FCAB60
{
    SharedRef_00000001405A5060 tRef;        // 0x00
    void* p08;                              // 0x08
    char aPad10[0x2F];
    unsigned char b3F;                      // 0x3F
    void* pDefault;                         // 0x40
    int nCount;                             // 0x48
    int n4C;                                // 0x4C
    unsigned char bState;                   // 0x50

    __forceinline void Clear()
    {
        sub_00000001405AD780(&tRef, nullptr);
        p08 = nullptr;
        pDefault = g_00000001425322C0;
        b3F = 0;
        nCount = 0;
        bState = 0;
    }
};

struct Record_140FCAB60
{
    void* p00;                              // 0x00
    Value_140FCAB60 tValue;                 // 0x08
    void* aSlots[4];                         // 0x60

    void Clear();
};

// 0x0000000140FCAB60
void Record_140FCAB60::Clear()
{
    tValue.Clear();
    for (int i = 0; i < 4; ++i)
        aSlots[i] = nullptr;
}
