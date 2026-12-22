extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// One field of a reflected type.
struct Field_14003E690
{
    const char* szName;                     // 0x00
    unsigned int nOffset;                   // 0x08
    int nCount;                             // 0x0C
    int nType : 16;                         // 0x10  31: a fixed array
    int nUnknown12 : 16;                    // 0x12
    int nElementType;                       // 0x14
};
struct TypeInfo_14003E690
{
    const char* szName;                     // 0x00
    const Field_14003E690* pFields;               // 0x08
    int nSize;                              // 0x10
    int nFields;                            // 0x14
    void* pfnCreate;                        // 0x18
};
extern TypeInfo_14003E690 g_0000000141DE1120;   // 0x0000000141DE1120
void sub_000000014005F410();   // 0x000000014005F410

// The table is filled at run time because its values come from functions in other files that only the link inlined.
// non-original: the barrier stands for them; without it the compiler makes the table constant data.
__forceinline const char* RuntimeName(const char* szName)
{
    _ReadWriteBarrier();
    return szName;
}

// Registers the dmDynamicTree::Node type: its fields (name, offset, count and kind), built on first use, its size and the function that
// makes one.
// 0x000000014003E690
void sub_000000014003E690()
{
    static Field_14003E690 s_aFields[] = {
        { RuntimeName("aabb"), 0, 0, 0xB, 0, 0 },
        { "userData", 0x20, 0, 8, 0, 0 },
        { "parent", 0x28, 0, 4, 0, 0 },
        { "child1", 0x2C, 0, 4, 0, 0 },
        { "child2", 0x30, 0, 4, 0, 0 },
        { "height", 0x34, 0, 4, 0, 0 },
    };
    g_0000000141DE1120.nFields = 6;
    g_0000000141DE1120.pfnCreate = (void*)sub_000000014005F410;
    g_0000000141DE1120.pFields = s_aFields;
    g_0000000141DE1120.szName = "dmDynamicTree::Node";
    g_0000000141DE1120.nSize = 0x40;
}

