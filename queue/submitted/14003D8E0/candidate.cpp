extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

struct Values_14003D8E0
{
    int a[4];
};
// One field of a reflected type.
struct Field_14003D8E0
{
    const char* szName;                     // 0x00
    unsigned int nOffset;                   // 0x08
    int nCount;                             // 0x0C
    short nType;                            // 0x10  31: a fixed array
    short nUnknown12;                       // 0x12
    int nElementType;                       // 0x14

    __forceinline Field_14003D8E0(const char* sz, unsigned int nAt, short nKind) : szName(sz), nOffset(nAt), nCount(0), nType(nKind), nUnknown12(0), nElementType(0) {}
    // An array: how many (or where the count is) and what of.
    __forceinline Field_14003D8E0(const char* sz, int nAt, int nMany, int nKind, int nElement) : szName(sz)
    {
        const Values_14003D8E0 t = { { nAt, nMany, nKind, nElement } };
        *(Values_14003D8E0*)&nOffset = t;
    }
};
struct TypeInfo_14003D8E0
{
    const char* szName;                     // 0x00
    const Field_14003D8E0* pFields;               // 0x08
    int nSize;                              // 0x10
    int nFields;                            // 0x14
    void* pfnCreate;                        // 0x18
};
extern TypeInfo_14003D8E0 g_0000000141DE1160;   // 0x0000000141DE1160
void sub_0000000140781BA0();   // 0x0000000140781BA0

// The table is filled at run time because its values come from functions in other files that only the link inlined.
// non-original: the barrier stands for them; without it the compiler makes the table constant data.
__forceinline const char* RuntimeName(const char* szName)
{
    _ReadWriteBarrier();
    return szName;
}

// Registers the dmBroadPhase type: its fields (name, offset, count and kind), built on first use, its size and the function that
// makes one.
// 0x000000014003D8E0
void sub_000000014003D8E0()
{
    static Field_14003D8E0 s_aFields[] = {
        { RuntimeName("trees"), 0x30, 4, 0x12, 3 },
        { "proxyCount", 0xD0, 4 },
    };
    g_0000000141DE1160.nFields = 2;
    g_0000000141DE1160.pfnCreate = (void*)sub_0000000140781BA0;
    g_0000000141DE1160.pFields = s_aFields;
    g_0000000141DE1160.szName = "dmBroadPhase";
    g_0000000141DE1160.nSize = 0xD8;
}

