extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// One field of a reflected type.
struct Field_14003D5B0
{
    const char* szName;                     // 0x00
    unsigned int nOffset;                   // 0x08
    int nCount;                             // 0x0C
    int nType : 16;                         // 0x10  31: a fixed array
    int nUnknown12 : 16;                    // 0x12
    int nElementType;                       // 0x14
};
struct TypeInfo_14003D5B0
{
    const char* szName;                     // 0x00
    const Field_14003D5B0* pFields;               // 0x08
    int nSize;                              // 0x10
    int nFields;                            // 0x14
    void* pfnCreate;                        // 0x18
};
extern TypeInfo_14003D5B0 g_0000000141DE1100;   // 0x0000000141DE1100
void sub_000000014076D130();   // 0x000000014076D130

// The table is filled at run time because its values come from functions in other files that only the link inlined.
// non-original: the barrier stands for them; without it the compiler makes the table constant data.
__forceinline const char* RuntimeName(const char* szName)
{
    _ReadWriteBarrier();
    return szName;
}

// Registers the dmWorld type: its fields (name, offset, count and kind), built on first use, its size and the function that
// makes one.
// 0x000000014003D5B0
void sub_000000014003D5B0()
{
    static Field_14003D5B0 s_aFields[] = {
        { RuntimeName("m_index"), 0x504, 0, 6, 0, 0 },
        { "m_inv_dt0", 0x508, 0, 9, 0, 0 },
        { "m_gravity", 0x510, 0, 0xA, 0, 0 },
        { "m_broadPhase", 0x520, 0, 0x13, 0, 0 },
        { "m_bodies", 0x5F8, 0, 0x14, 0, 5 },
        { "m_fixtures", 0x628, 0, 0x18, 0, 5 },
        { "m_spheres", 0x640, 0, 0x19, 0, 5 },
        { "m_capsules", 0x658, 0, 0x1A, 0, 5 },
        { "m_polytopes", 0x670, 0, 0x1C, 0, 5 },
        { "m_contacts", 0x6B8, 0, 0x22, 0, 5 },
        { "m_convexContacts", 0x6D0, 0, 0x25, 0, 5 },
        { "m_awakeBodies", 0x7F0, 0, 4, 0, 4 },
        { "m_awakeContacts", 0x800, 0, 4, 0, 4 },
        { "m_useSleep", 0x834, 0, 1, 0, 0 },
        { "m_useWarmStarting", 0x835, 0, 1, 0, 0 },
        { "m_useContinuous", 0x836, 0, 1, 0, 0 },
    };
    g_0000000141DE1100.nFields = 16;
    g_0000000141DE1100.pfnCreate = (void*)sub_000000014076D130;
    g_0000000141DE1100.pFields = s_aFields;
    g_0000000141DE1100.szName = "dmWorld";
    g_0000000141DE1100.nSize = 1;
}

