// A view of elements that lie nStride bytes apart.
struct Slice_140911CF0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

// An attribute's key; 0 is none.
struct Key_1409117E0
{
    unsigned int nId;                       // 0x00

    __forceinline bool Empty() const { return nId == 0; }
    __forceinline bool operator==(const Key_1409117E0& t) const { return nId == t.nId; }
};

struct Attribute_1409117E0
{
    char* pData;                            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
    int nUnknown10;                         // 0x10
    Key_1409117E0 tKey;                     // 0x14
};

struct Base_1409117E0
{
    char aPad[0x28];
    Attribute_1409117E0* pAttributes;       // 0x28
    unsigned int nAttributes;               // 0x30
};

struct Table_140911CF0
{
    Base_1409117E0* pBase;                  // 0x00
};
Slice_140911CF0* sub_0000000140911CF0(Table_140911CF0* pTable, Slice_140911CF0* pOut, unsigned int nIndex);   // 0x0000000140911CF0

struct Mesh_1409117E0
{
    char aPad[0xA8];
    Table_140911CF0* pTable;                // 0xA8
};

struct Pair_1409117E0
{
    int nFirst;                             // 0x00
    int nSecond;                            // 0x04
};

struct Config_14092DA30;
extern int g_0000000141C48F60;   // 0x0000000141C48F60
extern Key_1409117E0 g_0000000141D642E0;   // 0x0000000141D642E0
// iblis: differs an attribute key struct: with a plain int the search keeps the key in another register
extern Config_14092DA30* g_00000001418BE870;   // 0x00000001418BE870

struct Pool_140912020
{
    bool Take(unsigned int* pSlot, int* pNumber, int nOwner, bool bPinned);   // 0x0000000140912020
};

// The index of the attribute with this key, the global "none" when the key is empty or not there.
static __forceinline unsigned int FindAttribute_1409117E0(const Table_140911CF0* pTable, const Key_1409117E0& tKey)
{
    if (!tKey.Empty())
    {
        const Base_1409117E0& tBase = *pTable->pBase;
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

// For each output element, reads the mesh's keyed attribute value and takes a slot for it, pinned when the element's flag
// says so. Stores the slot's number and the slot.
// 0x00000001409117E0
void sub_00000001409117E0(Slice_140911CF0* pOut, Slice_140911CF0* pFlags, Mesh_1409117E0* pMesh)
{
    char* pConfig = reinterpret_cast<char*>(g_00000001418BE870);
    Table_140911CF0* pTable = pMesh->pTable;
    Slice_140911CF0 tValues;
    sub_0000000140911CF0(pTable, &tValues, FindAttribute_1409117E0(pTable, g_0000000141D642E0));
    if (pOut->nCount > 0)
    {
        // non-original: a holder of one pointer, read through a reference, gives the original's registers
        struct { const char* p; } tHeld;
        tHeld.p = tValues.pData;
        const char*& pValues = tHeld.p;
        const unsigned int nValueStride = tValues.nStride;
        unsigned int i = 0;
        do
        {
            unsigned int nSlot = 0xFFFFFFFF;
            int nNumber = -1;
            const int nOwner = *reinterpret_cast<const int*>(pValues + i * nValueStride);
            const bool bPinned = pFlags->nCount > 0 ? *reinterpret_cast<const bool*>(pFlags->pData + i * pFlags->nStride) : false;
            reinterpret_cast<Pool_140912020*>(pConfig + 0x11180)->Take(&nSlot, &nNumber, nOwner, bPinned);
            *reinterpret_cast<Pair_1409117E0*>(pOut->pData + i * pOut->nStride) = Pair_1409117E0{ nNumber, static_cast<int>(nSlot) };
            ++i;
        } while (i < pOut->nCount);
    }
}
