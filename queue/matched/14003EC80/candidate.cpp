extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// One field of a reflected type.
struct Field_14003EC80
{
    const char* szName;                     // 0x00
    unsigned int nOffset;                   // 0x08
    int nCount;                             // 0x0C
    short nType;                            // 0x10  31: a fixed array
    short nUnknown12;                       // 0x12
    int nElementType;                       // 0x14
};
struct TypeInfo_14003EC80
{
    const char* szName;                     // 0x00
    const Field_14003EC80* pFields;               // 0x08
    int nSize;                              // 0x10
    int nFields;                            // 0x14
    void* pfnCreate;                        // 0x18
};
extern TypeInfo_14003EC80 g_0000000141DE13A0;   // 0x0000000141DE13A0
void sub_000000014005F410();   // 0x000000014005F410

// The table is filled at run time because its values come from functions in other files that only the link inlined.
// non-original: the barrier stands for them; without it the compiler makes the table constant data.
__forceinline const char* RuntimeName(const char* szName)
{
    _ReadWriteBarrier();
    return szName;
}

// Registers the dmConvexContact type: its fields (name, offset, count and kind), built on first use, its size and the function that
// makes one.
// 0x000000014003EC80
void sub_000000014003EC80()
{
    static Field_14003EC80 s_aFields[] = {
        { RuntimeName("index"), 0, 0, 4, 0, 0 },
        { "gjkCache", 4, 0, 0x23, 0, 0 },
        { "satCache", 0x10, 0, 0x24, 0, 0 },
    };
    g_0000000141DE13A0.nFields = 3;
    g_0000000141DE13A0.pfnCreate = (void*)sub_000000014005F410;
    g_0000000141DE13A0.pFields = s_aFields;
    g_0000000141DE13A0.szName = "dmConvexContact";
    g_0000000141DE13A0.nSize = 0x18;
}

