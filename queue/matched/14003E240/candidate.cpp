extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// One field of a reflected type.
struct Field_14003E240
{
    const char* szName;                     // 0x00
    unsigned int nOffset;                   // 0x08
    int nCount;                             // 0x0C
    int nType : 16;                         // 0x10  31: a fixed array
    int nUnknown12 : 16;                    // 0x12
    int nElementType;                       // 0x14
};
struct TypeInfo_14003E240
{
    const char* szName;                     // 0x00
    const Field_14003E240* pFields;               // 0x08
    int nSize;                              // 0x10
    int nFields;                            // 0x14
    void* pfnCreate;                        // 0x18
};
extern TypeInfo_14003E240 g_0000000141DE1240;   // 0x0000000141DE1240
void sub_0000000140786850();   // 0x0000000140786850
// iblis: differs only its address is taken here

// The table is filled at run time because its values come from functions in other files that only the link inlined.
// non-original: the barrier stands for them; without it the compiler makes the table constant data.
__forceinline const char* RuntimeName(const char* szName)
{
    _ReadWriteBarrier();
    return szName;
}

// Registers the dmCapsule type: its fields (name, offset, count and kind), built on first use, its size and the function that
// makes one.
// 0x000000014003E240
void sub_000000014003E240()
{
    static Field_14003E240 s_aFields[] = {
        { RuntimeName("m_p1"), 0, 0, 0xA, 0, 0 },
        { "m_p2", 0x10, 0, 0xA, 0, 0 },
        { "m_radius", 0x20, 0, 9, 0, 0 },
    };
    g_0000000141DE1240.nFields = 3;
    g_0000000141DE1240.pfnCreate = (void*)sub_0000000140786850;
    g_0000000141DE1240.pFields = s_aFields;
    g_0000000141DE1240.szName = "dmCapsule";
    g_0000000141DE1240.nSize = 0x30;
}

