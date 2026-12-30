// A view of elements that lie nStride bytes apart.
struct Slice_140911CF0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// An attribute's key; 0 is none.
struct Key_140911A50
{
    unsigned int nId;                       // 0x00

    __forceinline bool Empty() const { return nId == 0; }
    __forceinline bool operator==(const Key_140911A50& t) const { return nId == t.nId; }
};

struct Attribute_140911A50
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    int nUnknown10;                         // 0x10
    Key_140911A50 tKey;                     // 0x14
};

struct Base_140911A50
{
    char aPad[0x28];
    Attribute_140911A50* pAttributes;       // 0x28
    unsigned int nAttributes;               // 0x30
};

struct Table_140911CF0
{
    Base_140911A50* pBase;                  // 0x00
};
// non-original: noalias, the link had seen that it keeps none of the addresses it gets
__declspec(noalias) Slice_140911CF0* sub_0000000140911CF0(Table_140911CF0* pTable, Slice_140911CF0* pOut, unsigned int nIndex);   // 0x0000000140911CF0

struct Mesh_140911A50
{
    char aPad[0xA8];
    Table_140911CF0* pTable;                // 0xA8
};

struct Pair_140911A50
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
};

struct Config_14092DA30;
extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern Key_140911A50 g_0000000141D642E0;   // 0x0000000141D642E0
// iblis: differs an attribute key struct: with a plain int the search keeps the key in another register
extern Config_14092DA30* g_00000001418BE870;   // 0x00000001418BE870

struct Owner;
bool sub_0000000140911DB0(Owner* self, int first, int second, int third);   // 0x0000000140911DB0

// The index of the attribute with this key, the global "none" when the key is empty or not there.
static __forceinline unsigned int FindAttribute_140911A50(const Table_140911CF0* pTable, const Key_140911A50& tKey)
{
    if (!tKey.Empty())
    {
        const Base_140911A50& tBase = *pTable->pBase;
        unsigned int i = 0;
        if (i < tBase.nAttributes)
        {
            do
            {
                if (tKey == tBase.pAttributes[i].tKey)
                    return i;
                ++i;
            } while (i < tBase.nAttributes);
        }
    }
    return g_0000000141C48F60;
}

// A typed view of elements that lie nStride bytes apart.
template <typename T>
struct View_140911A50
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline unsigned int Count() const { return nCount; }
    __forceinline T& operator[](unsigned int n) const { return *reinterpret_cast<T*>(pData + nStride * n); }
};
// For each pair, writes 1 when the pool doesn't hold it for the keyed attribute's value, else 0.
static __forceinline void Inner_140911A50(Owner* pPool, View_140911A50<int>& tResults, View_140911A50<Pair_140911A50>& tPairs, Mesh_140911A50* pMesh)
{
    Table_140911CF0* pTable = pMesh->pTable;
    Slice_140911CF0 tSlice;
    sub_0000000140911CF0(pTable, &tSlice, FindAttribute_140911A50(pTable, g_0000000141D642E0));
    const View_140911A50<const int>& tValues = reinterpret_cast<const View_140911A50<const int>&>(tSlice);
    for (unsigned int i = 0; (unsigned int)i < tPairs.Count(); ++i)
    {
        const int nFirst = tPairs[i].nFirst;
        const int nSecond = tPairs[i].nSecond;
        const int nFree = !sub_0000000140911DB0(pPool, nSecond, nFirst, tValues[i]);
        tResults[i] = nFree;
    }
}

// The same with the shared config's pool.
// 0x0000000140911A50
void sub_0000000140911A50(Slice_140911CF0* pResults, Slice_140911CF0* pPairs, Mesh_140911A50* pMesh)
{
    Inner_140911A50(reinterpret_cast<Owner*>(reinterpret_cast<char*>(g_00000001418BE870) + 0x11180), reinterpret_cast<View_140911A50<int>&>(*pResults), reinterpret_cast<View_140911A50<Pair_140911A50>&>(*pPairs), pMesh);
}
