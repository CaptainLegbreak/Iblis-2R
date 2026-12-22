// 0x000000014003EA60  fills the reflection record of dmGJKCache: its name, its three fields (built once, in a
// function-local static), its size, its field count and its handler (the empty function shared by these records)

void sub_000000014005F410();   // 0x000000014005F410

struct Field_14003EA60
{
    ~Field_14003EA60() {}
    const char* szName;
    unsigned long long nOffset;
    unsigned long long nType;
    Field_14003EA60(const char* szNameIn, unsigned long long nOffsetIn, unsigned long long nTypeIn)
        : szName(szNameIn), nOffset(nOffsetIn), nType(nTypeIn) {}
};

struct Record_14003EA60
{
    const char* szName;                 // 0x00
    const Field_14003EA60* pFields;     // 0x08
    int nSize;                          // 0x10
    int nFields;                        // 0x14
    void (*pfnHandler)();               // 0x18
};

extern Record_14003EA60 g_0000000141DE1360;   // 0x0000000141DE1360

// 0x000000014003EA60
void sub_000000014003EA60()
{
    static const Field_14003EA60 s_aFields[] = {
        Field_14003EA60("metric", 0, 9),
        Field_14003EA60("keyA", 4, 7),
        Field_14003EA60("keyB", 8, 7),
    };
    g_0000000141DE1360.nFields = 3;
    g_0000000141DE1360.pfnHandler = sub_000000014005F410;
    g_0000000141DE1360.pFields = s_aFields;
    g_0000000141DE1360.szName = "dmGJKCache";
    g_0000000141DE1360.nSize = 0xC;
}
