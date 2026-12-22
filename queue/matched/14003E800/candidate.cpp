extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// One field of a reflected type.
struct Field_14003E800
{
    const char* szName;                     // 0x00
    unsigned int nOffset;                   // 0x08
    int nCount;                             // 0x0C
    int nType : 16;                         // 0x10  31: a fixed array
    int nUnknown12 : 16;                    // 0x12
    int nElementType;                       // 0x14
};
struct TypeInfo_14003E800
{
    const char* szName;                     // 0x00
    const Field_14003E800* pFields;               // 0x08
    int nSize;                              // 0x10
    int nFields;                            // 0x14
    void* pfnCreate;                        // 0x18
};
extern TypeInfo_14003E800 g_0000000141DE1140;   // 0x0000000141DE1140
void sub_0000000140791420();   // 0x0000000140791420
// iblis: differs only its address is taken here

// The table is filled at run time because its values come from functions in other files that only the link inlined.
// non-original: the barrier stands for them; without it the compiler makes the table constant data.
__forceinline const char* RuntimeName(const char* szName)
{
    _ReadWriteBarrier();
    return szName;
}

// Registers the dmDynamicTree type: its fields (name, offset, count and kind), built on first use, its size and the function that
// makes one.
// 0x000000014003E800
void sub_000000014003E800()
{
    static Field_14003E800 s_aFields[] = {
        { RuntimeName("nodes"), 0, 8, 0x11, 0, 1 },
        { "capacity", 8, 0, 4, 0, 0 },
        { "count", 0xC, 0, 4, 0, 0 },
        { "freeList", 0x10, 0, 4, 0, 0 },
        { "root", 0x14, 0, 4, 0, 0 },
        { "proxyCount", 0x18, 0, 4, 0, 0 },
        { "path", 0x1C, 0, 4, 0, 0 },
    };
    g_0000000141DE1140.nFields = 7;
    g_0000000141DE1140.pfnCreate = (void*)sub_0000000140791420;
    g_0000000141DE1140.pFields = s_aFields;
    g_0000000141DE1140.szName = "dmDynamicTree";
    g_0000000141DE1140.nSize = 0x28;
}

