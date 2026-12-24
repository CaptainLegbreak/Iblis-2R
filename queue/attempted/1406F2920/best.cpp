extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// One field of a reflected type.
struct Field_1406F2920
{
    const char* szName;                     // 0x00
    unsigned int nOffset;                   // 0x08
    int nCount;                             // 0x0C
    short nType;                            // 0x10  31: a fixed array
    short nUnknown12;                       // 0x12
    int nElementType;                       // 0x14

    __forceinline Field_1406F2920(const char* sz, unsigned int nAt, short nKind) : szName(sz), nOffset(nAt), nCount(0), nType(nKind), nUnknown12(0), nElementType(0) {}
    // An array: how many (or where the count is) and what of.
    __forceinline Field_1406F2920(const char* sz, int nAt, int nMany, int nKind, int nElement) : szName(sz)
    {
        int* p = (int*)&nOffset;
        p[0] = nAt;
        p[1] = nMany;
        p[2] = nKind;
        p[3] = nElement;
    }
};
struct TypeInfo_1406F2920
{
    const char* szName;                     // 0x00
    const Field_1406F2920* pFields;               // 0x08
    int nSize;                              // 0x10
    int nFields;                            // 0x14
    void* pfnCreate;                        // 0x18
};
extern TypeInfo_1406F2920 g_0000000141CF2130;   // 0x0000000141CF2130
void sub_00000001407152A0();   // 0x00000001407152A0
// iblis: differs only its address is taken here

// The table is filled at run time because its values come from functions in other files that only the link inlined.
// non-original: the barrier stands for them; without it the compiler makes the table constant data.
__forceinline const char* RuntimeName(const char* szName)
{
    _ReadWriteBarrier();
    return szName;
}

// Registers the dmContact type: its fields (name, offset, count and kind), built on first use, its size and the function that
// makes one.
// 0x00000001406F2920
void sub_00000001406F2920()
{
    static Field_1406F2920 s_aFields[] = {
        Field_1406F2920(RuntimeName("index"), 0xC, 4),
        Field_1406F2920("edges", 0x14, 2, 0x21, 3),
        Field_1406F2920("manifolds", 0x30, 0x38, 0x20, 2),
        Field_1406F2920("subIndex", 0x3C, 4),
        Field_1406F2920("friction", 0x40, 9),
        Field_1406F2920("restitution", 0x44, 9),
        Field_1406F2920("rollingResistance", 0x48, 9),
        Field_1406F2920("awakeIndex", 0x4C, 4),
        Field_1406F2920("type", 0x50, 5),
        Field_1406F2920("isSolid", 0x51, 1),
        Field_1406F2920("isTouching", 0x52, 1),
    };
    g_0000000141CF2130.nFields = 11;
    g_0000000141CF2130.pfnCreate = (void*)sub_00000001407152A0;
    g_0000000141CF2130.pFields = s_aFields;
    g_0000000141CF2130.szName = "dmContact";
    g_0000000141CF2130.nSize = 0x58;
}

