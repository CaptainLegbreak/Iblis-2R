 
typedef void* (*AllocHook_140772820)(unsigned long long nSize, unsigned long long nAlignment, int nFlags);
extern AllocHook_140772820 g_0000000141CF8060;   // 0x0000000141CF8060
void* sub_0000000140771E50(unsigned long long nSize, unsigned long long nAlignment, int nFlags);   // 0x0000000140771E50
// iblis: differs called the way the allocation hook is called, since it stands in for the hook
typedef void (*Free_00000001405A5060)(void*, int);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
inline void* operator new(unsigned long long, void* pMemory) noexcept { return pMemory; }
void* sub_00000001402DCFB0(void* pValue);   // 0x00000001402DCFB0

struct Corner_140FDF1A0
{
    float x, y, z;

    Corner_140FDF1A0() { sub_00000001402DCFB0(this); }
};
template <class T> struct Array_140FDF1A0
{
    int nCount;                             // 0x00
    T* pData;                               // 0x08

    Array_140FDF1A0() : nCount(0), pData(nullptr) {}
};
// The search tree over a mesh: its bounds and three arrays.
struct Owner_14104E2B0
{
    Corner_140FDF1A0 tBounds[2];            // 0x00
    int n18; void* p20; int n28; void* p30; int n38; void* p40;

    Owner_14104E2B0() : n18(0), p20(nullptr), n28(0), p30(nullptr), n38(0), p40(nullptr) {} 
};
void sub_000000014104E2B0(Owner_14104E2B0* p);   // 0x000000014104E2B0

struct Index
{
    int nValue;
    Index(int n) : nValue(n) {}
    operator int() const { return nValue; }
};
struct Span_140FDF1A0
{
    void* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    Span_140FDF1A0() : pData(nullptr), nCount(0), nStride(0) {}
};
struct Columns_140FDF1A0
{
    char a00[0x40];
};
struct Indices_140FDF1A0
{
    const void* pData;                      // 0x00
    unsigned int nCount;                    // 0x08
    char a0C[0x4];
    unsigned int nType;                     // 0x10

    unsigned int Topology() const { return nType & 3; }
    unsigned int Size() const { return nType & 4 ? 2 : 4; }
};
struct Mesh_140FDF1A0
{
    char a00[0x10];
    union { Columns_140FDF1A0 tColumns; struct { char a10[0x3C]; unsigned int nFlags; }; };            // 0x10
    Indices_140FDF1A0 tIndices;             // 0x50
    char a68[0xE8];
    Owner_14104E2B0* pTree;                 // 0x150

    Span_140FDF1A0 GetColumn(Index nColumn) const;
    bool sub_0000000140FDF1A0(void* pSettings);   // 0x0000000140FDF1A0
};
extern int g_0000000141C48F60;   // 0x0000000141C48F60
Span_140FDF1A0 sub_0000000140FDFBB0(const Columns_140FDF1A0& tColumns, Index nColumn);   // 0x0000000140FDFBB0
bool sub_0000000141050E40(Owner_14104E2B0* pTree, unsigned int nTopology, unsigned int nIndexSize, unsigned int nIndices, const void* pIndices, const Span_140FDF1A0& tPositions, void* pSettings);   // 0x0000000141050E40

inline Owner_14104E2B0* NewTree()
{
    void* pMemory = g_0000000141CF8060 ? g_0000000141CF8060(sizeof(Owner_14104E2B0), 8, 0) : sub_0000000140771E50(sizeof(Owner_14104E2B0), 8, 0);
    return pMemory ? new (pMemory) Owner_14104E2B0() : 0;
}
inline void FreeObject(void* p)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(p, 0);
    else
        sub_0000000140771F10(p, 0);
}
inline void DeleteTree(Owner_14104E2B0*& p)
{
    if (Owner_14104E2B0* const pTree = p)
    {
        sub_000000014104E2B0(pTree);
        FreeObject(pTree);
    }
    p = nullptr;
}
inline Span_140FDF1A0 Mesh_140FDF1A0::GetColumn(Index nColumn) const
{
    if ((nFlags & 2) && nColumn != (int)g_0000000141C48F60)
        return sub_0000000140FDFBB0(tColumns, nColumn);
    return Span_140FDF1A0();
}

inline bool Build(Owner_14104E2B0* pTree, const Indices_140FDF1A0& t, const Span_140FDF1A0& tPositions, void* pSettings)
{
    const unsigned int nType = t.nType; const void* const pData = t.pData; const unsigned int nSize = nType & 4 ? 2 : 4; const unsigned int nCount = t.nCount;
    return sub_0000000141050E40(pTree, nType & 3, nSize, nCount, pData, tPositions, pSettings);
}

inline void NewTree(Owner_14104E2B0*& p) { p = NewTree(); }
struct TreePtr { Owner_14104E2B0* p; };
// Builds the mesh's search tree when it has none; tells whether there is one.
// 0x0000000140FDF1A0
bool Mesh_140FDF1A0::sub_0000000140FDF1A0(void* pSettings)
{
    if (!pTree)
    {
        Owner_14104E2B0* pNew = NewTree();
        const Index tZero = { 0 };
        Owner_14104E2B0*& pSlot = pTree; pSlot = pNew;
        if (pNew && !Build(pNew, tIndices, GetColumn(tZero), pSettings))
        {
            DeleteTree(pTree);
            return false;
        }
    }
    return pTree != nullptr;
}
