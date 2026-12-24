// 0x0000000140C43260  lane 2r-djd1
// Constructs the object on top of its base: sets the kind to 8, installs its vtable,
// starts an empty short string at +0xA90 and clears the list at +0xAB8.

void* Base_140649500(void* pMemory, void* pArg1, void* pArg2);   // 0x00000001405FD100

extern void* g_00000001416A84B0[];   // 0x00000001416A84B0

// A string with a 16-byte inline buffer; the top bit of the capacity word marks storage it does not own.
struct String_140C43260
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity;               // 0x10
    char aBuffer[0x10];                         // 0x18

    String_140C43260()
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000full;
        pData[0] = 0;
    }
};

// A name and three cleared pointers (same shape as the object built by 0x140489BC0).
struct Named_140C43260
{
    String_140C43260 tName;                     // 0x00
    void* pUnk28;                               // 0x28
    void* pUnk30;                               // 0x30
    void* pUnk38;                               // 0x38

    Named_140C43260() : pUnk28(nullptr), pUnk30(nullptr), pUnk38(nullptr) {}
};

struct Base_140C43260
{
    virtual void Slot0();
    char aBase[0xA80];                          // 0x008

    Base_140C43260(void* pArg1, void* pArg2);   // 0x00000001405FD100
};

struct Object_140C43260 : Base_140C43260
{
    int nKind;                                  // 0xA88
    Named_140C43260 tNamed;                     // 0xA90

    void Slot0() override;                      // 0x0000000140C432D0
    Object_140C43260(void* pArg1, void* pArg2);
};

// 0x0000000140C43260
Object_140C43260::Object_140C43260(void* pArg1, void* pArg2)
    : Base_140C43260(pArg1, pArg2), nKind(8)
{
}
