extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// One field of a reflected type.
struct Field_14003E9B0
{
    const char* szName;                     // 0x00
    unsigned int nOffset;                   // 0x08
    int nCount;                             // 0x0C
    int nType : 16;                         // 0x10  31: a fixed array
    int nUnknown12 : 16;                    // 0x12
    int nElementType;                       // 0x14
};
struct TypeInfo_14003E9B0
{
    const char* szName;                     // 0x00
    const Field_14003E9B0* pFields;               // 0x08
    int nSize;                              // 0x10
    int nFields;                            // 0x14
    void* pfnCreate;                        // 0x18
};
extern TypeInfo_14003E9B0 g_0000000141CF2150;   // 0x0000000141CF2150
void sub_0000000140063C80();   // 0x0000000140063C80

// The table is filled at run time because its values come from functions in other files that only the link inlined.
// non-original: the barrier stands for them; without it the compiler makes the table constant data.
__forceinline const char* RuntimeName(const char* szName)
{
    _ReadWriteBarrier();
    return szName;
}

// Registers the dmGJKCache type: its fields (name, offset, count and kind), built on first use, its size and the function that
// makes one.
// 0x000000014003E9B0
void sub_000000014003E9B0()
{
    static Field_14003E9B0 s_aFields[] = {
        { RuntimeName("metric"), 0, 0, 9, 0, 0 },
        { "keyA", 4, 0, 7, 0, 0 },
        { "keyB", 8, 0, 7, 0, 0 },
    };
    g_0000000141CF2150.nFields = 3;
    g_0000000141CF2150.pfnCreate = (void*)sub_0000000140063C80;
    g_0000000141CF2150.pFields = s_aFields;
    g_0000000141CF2150.szName = "dmGJKCache";
    g_0000000141CF2150.nSize = 0xC;
}

