extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)

// One field of a reflected type.
struct Field_14003E460
{
    const char* szName;                     // 0x00
    unsigned int nOffset;                   // 0x08
    int nCount;                             // 0x0C
    short nType;                            // 0x10  31: a fixed array
    short nUnknown12;                       // 0x12
    int nElementType;                       // 0x14

    __forceinline Field_14003E460(const char* sz, unsigned int nAt, short nKind) : szName(sz), nOffset(nAt), nCount(0), nType(0), nUnknown12(0), nElementType(0) { *(long long*)&nType = nKind; }
    // An array: how many (or where the count is) and what of.
    __forceinline Field_14003E460(const char* sz, int nAt, int nMany, int nKind, int nElement) : szName(sz)
    {
        int* p = (int*)&nOffset;
        p[0] = nAt;
        p[1] = nMany;
        p[2] = nKind;
        p[3] = nElement;
    }
};
struct TypeInfo_14003E460
{
    const char* szName;                     // 0x00
    const Field_14003E460* pFields;               // 0x08
    int nSize;                              // 0x10
    int nFields;                            // 0x14
    void* pfnCreate;                        // 0x18
};
extern TypeInfo_14003E460 g_0000000141DE1280;   // 0x0000000141DE1280
struct State_1407880E0
{
    void Reset();   // 0x00000001407880E0
};
// The address of a method, for a table that holds plain pointers.
union Method
{
    void (State_1407880E0::*pfnMethod)();
    void* pAddress;
};

// The table is filled at run time because its values come from functions in other files that only the link inlined.
// non-original: the barrier stands for them; without it the compiler makes the table constant data.
__forceinline const char* RuntimeName(const char* szName)
{
    _ReadWriteBarrier();
    return szName;
}

// Registers the dmPolytope type: its fields (name, offset, count and kind), built on first use, its size and the function that
// makes one.
// 0x000000014003E460
void sub_000000014003E460()
{
    static Field_14003E460 s_aFields[] = {
        { RuntimeName("m_centroid"), 0, 0xA },
        { "m_vertices", 0x10, 0x30, 0xA, 2 },
        { "m_planes", 0x18, 0x34, 0xA, 2 },
        { "m_faceSubEdges", 0x20, 0x34, 5, 2 },
        { "m_subEdges", 0x28, 0x38, 0x1B, 2 },
        { "m_vertexCount", 0x30, 4 },
        { "m_faceCount", 0x34, 4 },
        { "m_subEdgeCount", 0x38, 4 },
        { "m_volume", 0x3C, 9 },
        { "m_area", 0x40, 9 },
        { "m_lengthScale", 0x44, 9 },
    };
    g_0000000141DE1280.nFields = 11;
    g_0000000141DE1280.pfnCreate = Method{&State_1407880E0::Reset}.pAddress;
    g_0000000141DE1280.pFields = s_aFields;
    g_0000000141DE1280.szName = "dmPolytope";
    g_0000000141DE1280.nSize = 0x50;
}

