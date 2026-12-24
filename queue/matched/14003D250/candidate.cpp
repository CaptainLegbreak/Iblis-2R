extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// One field of a reflected type.
struct Field_14003D250
{
    const char* szName;                     // 0x00
    unsigned int nOffset;                   // 0x08
    int nCount;                             // 0x0C
    int nType : 16;                         // 0x10  31: a fixed array
    int nUnknown12 : 16;                    // 0x12
    int nElementType;                       // 0x14
};
struct TypeInfo_14003D250
{
    const char* szName;                     // 0x00
    const Field_14003D250* pFields;               // 0x08
    int nSize;                              // 0x10
    int nFields;                            // 0x14
    void* pfnCreate;                        // 0x18
};
extern TypeInfo_14003D250 g_0000000141CF1ED0;   // 0x0000000141CF1ED0
void sub_0000000140063C80();   // 0x0000000140063C80

// The table is filled at run time because its values come from functions in other files that only the link inlined.
// non-original: the barrier stands for them; without it the compiler makes the table constant data.
__forceinline const char* RuntimeName(const char* szName)
{
    _ReadWriteBarrier();
    return szName;
}

// Registers the dmSweep type: its fields (name, offset, count and kind), built on first use, its size and the function that
// makes one.
// 0x000000014003D250
void sub_000000014003D250()
{
    static Field_14003D250 s_aFields[] = {
        { RuntimeName("center"), 0, 0, 0xA, 0, 0 },
        { "quaternion", 0x10, 0, 0xA, 0, 0 },
        { "localCenter", 0x20, 0, 0xA, 0, 0 },
        { "center0", 0x30, 0, 0xA, 0, 0 },
        { "quaternion0", 0x40, 0, 0xA, 0, 0 },
        { "alpha0", 0x50, 0, 0xA, 0, 0 },
    };
    g_0000000141CF1ED0.nFields = 6;
    g_0000000141CF1ED0.pfnCreate = (void*)sub_0000000140063C80;
    g_0000000141CF1ED0.pFields = s_aFields;
    g_0000000141CF1ED0.szName = "dmSweep";
    g_0000000141CF1ED0.nSize = 0x60;
}

