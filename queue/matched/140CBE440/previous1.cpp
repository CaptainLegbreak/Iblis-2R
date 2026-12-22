// 0x0000000140CBE440  lane 2r-djd1
// Constructs the object on top of its base: sets the kind to 8, installs its vtable,
// starts an empty short string at +0xA90 and clears the list at +0xAB8.

void* sub_000000014066CA40(void* pMemory, void* pArg1, void* pArg2);   // 0x000000014066CA40

extern const char g_0000000141795828[];   // 0x0000000141795828
// iblis: differs this unit's own types for the same values

// A string with a 16-byte inline buffer; the top bit of the capacity word marks storage it does not own.
struct String_140CBE440
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x10];                         // 0x18

    String_140CBE440()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000full;
        pData[0] = 0;
    }
};

// A name and three cleared pointers (same shape as the object built by 0x1404D6310).
struct Named_140CBE440
{
    String_140CBE440 tName;                     // 0x00
    void* pUnk28;                               // 0x28
    void* pUnk30;                               // 0x30
    void* pUnk38;                               // 0x38

    Named_140CBE440() : pUnk28(nullptr), pUnk30(nullptr), pUnk38(nullptr) {}
};

struct Base_140CBE440
{
    virtual void Slot0();
    char aBase[0xA80];                          // 0x008

    Base_140CBE440(void* pArg1, void* pArg2);   // 0x000000014066CA40
};

struct Object_140CBE440 : Base_140CBE440
{
    int nKind;                                  // 0xA88
    Named_140CBE440 tNamed;                     // 0xA90

    void Slot0() override;                      // 0x0000000140CBE4B0
    Object_140CBE440(void* pArg1, void* pArg2);
};

// 0x0000000140CBE440
Object_140CBE440::Object_140CBE440(void* pArg1, void* pArg2)
    : Base_140CBE440(pArg1, pArg2), nKind(8)
{
}
