// Registers the dmContact::Edge type: its three 32-bit fields (name, offset, size), built on first use, its size
// and its create function.
struct Field_14003DCC0
{
    const char* szName;                     // 0x00
    unsigned long long nOffset;             // 0x08
    unsigned long long nSize;               // 0x10

    Field_14003DCC0(const char* szFieldName, unsigned long long nFieldOffset, unsigned long long nFieldSize)
        : szName(szFieldName), nOffset(nFieldOffset), nSize(nFieldSize)
    {
    }
};

struct TypeInfo_14003DCC0
{
    const char* szName;                     // 0x00
    const Field_14003DCC0* pFields;         // 0x08
    int nSize;                              // 0x10
    int nFields;                            // 0x14
    void* pfnCreate;                        // 0x18
};
extern TypeInfo_14003DCC0 g_0000000141DE1320;   // 0x0000000141DE1320

void sub_000000014005F410();   // 0x000000014005F410

// The reflected type.
struct Edge_14003DCC0
{
    int fixtureIndex;                       // 0x00
    int prevKey;                            // 0x04
    int nextKey;                            // 0x08
};

// the field's offset written the classic way (a null-pointer member address), which is not a constant expression
#define FIELD_14003DCC0(T, m) Field_14003DCC0(#m, (unsigned long long)&((T*)nullptr)->m, sizeof(((T*)nullptr)->m))

// 0x000000014003DCC0
void sub_000000014003DCC0()
{
    static Field_14003DCC0 s_aFields[] = {
        FIELD_14003DCC0(Edge_14003DCC0, fixtureIndex),
        FIELD_14003DCC0(Edge_14003DCC0, prevKey),
        FIELD_14003DCC0(Edge_14003DCC0, nextKey),
    };
    g_0000000141DE1320.nFields = 3;
    g_0000000141DE1320.pfnCreate = (void*)sub_000000014005F410;
    g_0000000141DE1320.pFields = s_aFields;
    g_0000000141DE1320.szName = "dmContact::Edge";
    g_0000000141DE1320.nSize = sizeof(Edge_14003DCC0);
}
