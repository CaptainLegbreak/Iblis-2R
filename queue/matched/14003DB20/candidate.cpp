extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// One field of a reflected type.
struct Field_14003DB20
{
    const char* szName;                     // 0x00
    unsigned int nOffset;                   // 0x08
    int nCount;                             // 0x0C
    int nType : 16;                         // 0x10  31: a fixed array
    int nUnknown12 : 16;                    // 0x12
    int nElementType;                       // 0x14
};
struct TypeInfo_14003DB20
{
    const char* szName;                     // 0x00
    const Field_14003DB20* pFields;               // 0x08
    int nSize;                              // 0x10
    int nFields;                            // 0x14
    void* pfnCreate;                        // 0x18
};
extern TypeInfo_14003DB20 g_0000000141DE1300;   // 0x0000000141DE1300
void sub_000000014005F410();   // 0x000000014005F410

// The table is filled at run time because its values come from functions in other files that only the link inlined.
// non-original: the barrier stands for them; without it the compiler makes the table constant data.
__forceinline const char* RuntimeName(const char* szName)
{
    _ReadWriteBarrier();
    return szName;
}

// Registers the dmManifold type: its fields (name, offset, count and kind), built on first use, its size and the function that
// makes one.
// 0x000000014003DB20
void sub_000000014003DB20()
{
    static Field_14003DB20 s_aFields[] = {
        { RuntimeName("points"), 0, 4, 0x1F, 0, 3 },
        { "normal", 0xC0, 0, 0xA, 0, 0 },
        { "tangentImpulse", 0xD0, 0, 0xA, 0, 0 },
        { "rollingImpulse", 0xE0, 0, 0xA, 0, 0 },
        { "twistImpulse", 0xF0, 0, 9, 0, 0 },
        { "materialIdB", 0xF4, 0, 6, 0, 0 },
        { "pointCount", 0xF6, 0, 3, 0, 0 },
    };
    g_0000000141DE1300.nFields = 7;
    g_0000000141DE1300.pfnCreate = (void*)sub_000000014005F410;
    g_0000000141DE1300.pFields = s_aFields;
    g_0000000141DE1300.szName = "dmManifold";
    g_0000000141DE1300.nSize = 0x100;
}

