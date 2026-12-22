extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// One field of a reflected type.
struct Field_14003EB60
{
    const char* szName;                     // 0x00
    unsigned int nOffset;                   // 0x08
    int nCount;                             // 0x0C
    int nType : 16;                         // 0x10  31: a fixed array
    int nUnknown12 : 16;                    // 0x12
    int nElementType;                       // 0x14
};
struct TypeInfo_14003EB60
{
    const char* szName;                     // 0x00
    const Field_14003EB60* pFields;               // 0x08
    int nSize;                              // 0x10
    int nFields;                            // 0x14
    void* pfnCreate;                        // 0x18
};
extern TypeInfo_14003EB60 g_0000000141DE1380;   // 0x0000000141DE1380
void sub_000000014005F410();   // 0x000000014005F410

// The table is filled at run time because its values come from functions in other files that only the link inlined.
// non-original: the barrier stands for them; without it the compiler makes the table constant data.
__forceinline const char* RuntimeName(const char* szName)
{
    _ReadWriteBarrier();
    return szName;
}

// Registers the dmSATCache type: its fields (name, offset, count and kind), built on first use, its size and the function that
// makes one.
// 0x000000014003EB60
void sub_000000014003EB60()
{
    static Field_14003EB60 s_aFields[] = {
        { RuntimeName("separation"), 0, 0, 9, 0, 0 },
        { "indexA", 4, 0, 5, 0, 0 },
        { "indexB", 5, 0, 5, 0, 0 },
        { "type", 6, 0, 5, 0, 0 },
    };
    g_0000000141DE1380.nFields = 4;
    g_0000000141DE1380.pfnCreate = (void*)sub_000000014005F410;
    g_0000000141DE1380.pFields = s_aFields;
    g_0000000141DE1380.szName = "dmSATCache";
    g_0000000141DE1380.nSize = 8;
}

