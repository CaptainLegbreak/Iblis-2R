// 0x000000014055C1D0: finds the component for an entity handle: page (bits 8-19) and slot (bits 0-7) in a sparse table
// whose entries give the 20-bit dense index (0xFFFFF when absent); returns 0 when there is none.

struct Component_14055C1D0
{
    char aData[0x18];
};

struct Storage_14055C1D0
{
    void* pUnknown00;
    unsigned int** ppFirst;                 // 0x08
    unsigned int** ppLast;                  // 0x10
    char pad18[0x38 - 0x18];
    Component_14055C1D0* pDense;                 // 0x38
};

void* sub_000000014058F9C0(void* pObject);   // 0x000000014058F9C0

// 0x000000014055C1D0
Component_14055C1D0* sub_000000014055C1D0(void* pObject, unsigned int nHandle)
{
    Storage_14055C1D0* pStorage = (Storage_14055C1D0*)sub_000000014058F9C0(pObject);
    unsigned long long nPage = (nHandle >> 8) & 0xFFF;
    if (nPage < (unsigned long long)(pStorage->ppLast - pStorage->ppFirst))
    {
        unsigned int* pEntries = pStorage->ppFirst[nPage];
        if (pEntries && (pEntries[nHandle & 0xFF] & 0xFFFFF) != 0xFFFFF)
            return &pStorage->pDense[pEntries[nHandle & 0xFF]];
    }
    return 0;
}
