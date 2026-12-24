class Index_140AF1610
{
public:
    int sub_0000000140AF3110(const unsigned int* pKey, unsigned int nSlot);   // 0x0000000140AF3110
};

struct Item_140AF1610
{
    void* pUnused00;                // 0x00
    unsigned int nSize;             // 0x08
};

class Cache_140AF1610
{
public:
    char pad00[0x48];               // 0x00
    unsigned long long nTotal;      // 0x48
    Index_140AF1610 tIndex;         // 0x50
    char pad51[0x1F];               // 0x51
    unsigned int nSlotCount;        // 0x70

    bool sub_0000000140AF1610(const unsigned int* pKey, const Item_140AF1610* pItem);
};

// Counts the item's size when its key is not indexed yet.
// 0x0000000140AF1610
bool Cache_140AF1610::sub_0000000140AF1610(const unsigned int* pKey, const Item_140AF1610* pItem)
{
    const unsigned int nSize = pItem->nSize;
    if (nSize == 0x1E)
        return true;
    if (tIndex.sub_0000000140AF3110(pKey, (nSlotCount - 1) & *pKey) == -1)
        nTotal += nSize;
    return true;
}
