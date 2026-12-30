// A view of elements that lie nStride bytes apart.
struct Slice_140911CF0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// An attribute's key; 0 is none.
struct Key_1409113F0
{
    unsigned int nId;                       // 0x00

    __forceinline bool Empty() const { return nId == 0; }
    __forceinline bool operator==(const Key_1409113F0& t) const { return nId == t.nId; }
};

struct Attribute_1409113F0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    int nUnknown10;                         // 0x10
    Key_1409113F0 tKey;                     // 0x14
};

struct Base_1409113F0
{
    char aPad[0x28];
    Attribute_1409113F0* pAttributes;       // 0x28
    unsigned int nAttributes;               // 0x30
};

struct Table_140911CF0
{
    Base_1409113F0* pBase;                  // 0x00
};
// non-original: noalias, the link had seen that it keeps none of the addresses it gets
__declspec(noalias) Slice_140911CF0* sub_0000000140911CF0(Table_140911CF0* pTable, Slice_140911CF0* pOut, unsigned int nIndex);   // 0x0000000140911CF0

struct Named_1409113F0
{
    char aPad[0x28];
    char tName[1];                          // 0x28
};
struct Holder_1409113F0
{
    char aPad[0x18];
    Named_1409113F0* pNamed;                // 0x18
};
struct Mesh_1409113F0
{
    char aPad[0x98];
    Holder_1409113F0* pHolder;              // 0x98
    char aPadA0[8];
    Table_140911CF0* pTable;                // 0xA8
};
struct Checker_1409113F0
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual bool Check(const void* pName);
};
struct Shared_1409113F0
{
    char aPad[0x18];
    Checker_1409113F0*** pppChecker;        // 0x18
    char aPad20[0xA0];
    char tSlots[1];                         // 0xC0
};

struct Pair_1409113F0
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
};

struct Config_14092DA30;
extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern Key_1409113F0 g_0000000141D642E0;   // 0x0000000141D642E0
// iblis: differs an attribute key struct: with a plain int the search keeps the key in another register
extern Config_14092DA30* g_00000001418BE870;   // 0x00000001418BE870

struct SlotTable_140911B30;
void sub_0000000140911B30(SlotTable_140911B30* pThis, unsigned int nSlot, int nOwner, int nKey, bool bHeld, bool bRelease);   // 0x0000000140911B30
struct Block_1408CA840;
extern Block_1408CA840 g_0000000141EA7150;   // 0x0000000141EA7150

// The index of the attribute with this key, the global "none" when the key is empty or not there.
static __forceinline unsigned int FindAttribute_1409113F0(const Table_140911CF0* pTable, const Key_1409113F0& tKey)
{
    if (!tKey.Empty())
    {
        const Base_1409113F0& tBase = *pTable->pBase;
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
struct View_1409113F0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C

    __forceinline unsigned int Count() const { return nCount; }
    __forceinline T& operator[](unsigned int n) const { return *reinterpret_cast<T*>(pData + nStride * n); }
};
// Whether the shared checker holds the owner's name.
static __forceinline bool IsHeld_1409113F0(Shared_1409113F0* pShared, Holder_1409113F0* pHolder)
{
    Named_1409113F0* pNamed = pHolder->pNamed;
    const void* pName = pNamed ? static_cast<const void*>(pNamed->tName) : static_cast<const void*>(&g_0000000141EA7150);
    return (**pShared->pppChecker)->Check(pName);
}

// Updates the slot of each pair with the keyed attribute's value, whether the name is held and the pair's flag.
static __forceinline void Inner_1409113F0(void* pUnused, View_1409113F0<Pair_1409113F0>& tPairs, View_1409113F0<bool>& tFlags, Mesh_1409113F0* pMesh)
{
    Shared_1409113F0* pShared = reinterpret_cast<Shared_1409113F0*>(g_00000001418BE870);
    SlotTable_140911B30* pPool = reinterpret_cast<SlotTable_140911B30*>(pShared->tSlots);
    Table_140911CF0* pTable = pMesh->pTable;
    Slice_140911CF0 tSlice;
    sub_0000000140911CF0(pTable, &tSlice, FindAttribute_1409113F0(pTable, g_0000000141D642E0));
    const View_1409113F0<const int>& tValues = reinterpret_cast<const View_1409113F0<const int>&>(tSlice);
    const bool bHeld = IsHeld_1409113F0(pShared, pMesh->pHolder);
    for (unsigned int i = 0; i < tPairs.Count(); ++i)
    {
        sub_0000000140911B30(pPool, tPairs[i].nSecond, tPairs[i].nFirst, tValues[i], bHeld, tFlags[i]);
    }
}

// 0x00000001409113F0
void sub_00000001409113F0(void* pUnused, Slice_140911CF0* pPairs, Slice_140911CF0* pFlags, Mesh_1409113F0* pMesh)
{
    Inner_1409113F0(pUnused, reinterpret_cast<View_1409113F0<Pair_1409113F0>&>(*pPairs), reinterpret_cast<View_1409113F0<bool>&>(*pFlags), pMesh);
}
