// 0x0000000140561090: finds the component for an entity handle: page (bits 8-19) and slot (bits 0-7) in a sparse table
// whose entries give the 20-bit dense index (0xFFFFF when absent); returns 0 when there is none.

struct Component_140561090
{
    char aData[0x28];
};

struct Storage_140561090
{
    void* pUnknown00;
    unsigned int** ppFirst;                 // 0x08
    unsigned int** ppLast;                  // 0x10
    char pad18[0x38 - 0x18];
    Component_140561090* pDense;                 // 0x38
};

void* sub_0000000140593130(void* pKey);   // 0x0000000140593130

// 0x0000000140561090
Component_140561090* sub_0000000140561090(void* pKey, unsigned int nHandle)
{
    Storage_140561090* pStorage = (Storage_140561090*)sub_0000000140593130(pKey);
    unsigned long long nPage = (nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pStorage->ppLast - pStorage->ppFirst))
    {
        unsigned int* pEntries = pStorage->ppFirst[nPage];
        if (pEntries && (pEntries[nHandle & 0xFF] & 0xFFFFF) != 0xFFFFF)
            return &pStorage->pDense[pEntries[nHandle & 0xFF]];
    }
    return 0;
}
