// Writes the descriptors of a run of resources into the staging table for one root parameter's range, marks the
// parameter dirty, then tracks each resource that has a residency state.
struct Range_140A2F4B0
{
    void* pUnk00;                           // 0x00
    unsigned int nOffset;                   // 0x08
    unsigned int nUnk0C;                    // 0x0C
};
struct Table_140A2F4B0
{
    Range_140A2F4B0* pRanges;               // 0x00
    void* pUnk08;                           // 0x08
    unsigned int nBase;                     // 0x10
    unsigned int nUnk14;                    // 0x14
};
struct State_140A2F4B0
{
    void* pUnk00;                           // 0x00
    void* pTracked;                         // 0x08
};
struct Resource_140A2F4B0
{
    void* pUnk00;                           // 0x00
    unsigned long long nDescriptor;         // 0x08
    char aUnk10[0x18];
    State_140A2F4B0* pState;                // 0x28
};
struct Resource_140A2F2A0;
void sub_0000000140A1EA30(void* pTracker, Resource_140A2F2A0* pState);   // 0x0000000140A1EA30
struct CmdList_140A2F4B0
{
    char aUnk000[0x58];
    void* pTracker;                         // 0x058
    char aUnk060[0x80];
    unsigned long long nDirty;              // 0x0E0
    char aUnk0E8[0x20];
    Table_140A2F4B0* pTables;               // 0x108
    char aUnk110[0x8];
    unsigned long long* pStaging;           // 0x118

    void SetResources(unsigned int nParameter, unsigned int nRange, unsigned int nOffset, unsigned int nCount, Resource_140A2F4B0* const* ppResources);
};
// 0x0000000140A2F4B0
void CmdList_140A2F4B0::SetResources(unsigned int nParameter, unsigned int nRange, unsigned int nOffset, unsigned int nCount, Resource_140A2F4B0* const* ppResources)
{
    Table_140A2F4B0* pTable = &pTables[nParameter];
    unsigned long long* pDest = &pStaging[pTable->pRanges[nRange].nOffset + pTable->nBase + nOffset];
    for (unsigned int i = 0; i < nCount; ++i)
        pDest[i] = ppResources[i]->nDescriptor;
    nDirty |= 1ull << nParameter;
    for (unsigned int i = 0; i < nCount; ++i, ++ppResources)
    {
        State_140A2F4B0* pState = (*ppResources)->pState;
        if (pState && pState->pTracked)
            sub_0000000140A1EA30(pTracker, reinterpret_cast<Resource_140A2F2A0*>(pState));
    }
}
