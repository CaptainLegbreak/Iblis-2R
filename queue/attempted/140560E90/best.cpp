// 0x0000000140560E90: finds the component for an entity handle: page (bits 8-19) and slot (bits 0-7) in a sparse table
// whose entries give the 20-bit dense index (0xFFFFF when absent); returns 0 when there is none.

struct Component_140560E90
{
    char aData[0xA0];
};

struct Storage_140560E90
{
    void* pUnknown00;
    unsigned int** ppFirst;                 // 0x08
    unsigned int** ppLast;                  // 0x10
    char pad18[0x38 - 0x18];
    Component_140560E90* pDense;                 // 0x38
};

void* sub_0000000140592D10(void* pObject);   // 0x0000000140592D10

inline unsigned int* FindEntry_140560E90(Storage_140560E90* pStorage, unsigned int nHandle)
{
    unsigned long long nPage = (nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pStorage->ppLast - pStorage->ppFirst))
    {
        unsigned int* pEntries = pStorage->ppFirst[nPage];
        if (pEntries && (pEntries[nHandle & 0xFF] & 0xFFFFF) != 0xFFFFF)
            return &pEntries[nHandle & 0xFF];
    }
    return 0;
}

// 0x0000000140560E90
Component_140560E90* sub_0000000140560E90(void* pObject, unsigned int nHandle)
{
    Storage_140560E90* pStorage = (Storage_140560E90*)sub_0000000140592D10(pObject);
    unsigned int* pEntry = FindEntry_140560E90(pStorage, nHandle);
    if (pEntry)
        return &pStorage->pDense[*pEntry];
    return 0;
}
