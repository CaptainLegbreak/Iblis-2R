extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// One field of a reflected type.
struct Field_14003D480
{
    const char* szName;                     // 0x00
    unsigned int nOffset;                   // 0x08
    int nCount;                             // 0x0C
    int nType : 16;                         // 0x10  31: a fixed array
    int nUnknown12 : 16;                    // 0x12
    int nElementType;                       // 0x14
};
struct TypeInfo_14003D480
{
    const char* szName;                     // 0x00
    const Field_14003D480* pFields;               // 0x08
    int nSize;                              // 0x10
    int nFields;                            // 0x14
    void* pfnCreate;                        // 0x18
};
extern TypeInfo_14003D480 g_0000000141DE11C0;   // 0x0000000141DE11C0
void sub_0000000140765E30();   // 0x0000000140765E30
// iblis: differs only its address is taken here

// The table is filled at run time because its values come from functions in other files that only the link inlined.
// non-original: the barrier stands for them; without it the compiler makes the table constant data.
__forceinline const char* RuntimeName(const char* szName)
{
    _ReadWriteBarrier();
    return szName;
}

// Registers the dmFilter type: its fields (name, offset, count and kind), built on first use, its size and the function that
// makes one.
// 0x000000014003D480
void sub_000000014003D480()
{
    static Field_14003D480 s_aFields[] = {
        { RuntimeName("categoryBits"), 0, 0, 6, 0, 0 },
        { "includeMask", 2, 0, 6, 0, 0 },
        { "groupIndex", 4, 0, 3, 0, 0 },
    };
    g_0000000141DE11C0.nFields = 3;
    g_0000000141DE11C0.pfnCreate = (void*)sub_0000000140765E30;
    g_0000000141DE11C0.pFields = s_aFields;
    g_0000000141DE11C0.szName = "dmFilter";
    g_0000000141DE11C0.nSize = 6;
}

