struct Record_140596C30
{
    char aData[0x6B0];
};

struct Callback_140596C30
{
    void (*pfnCallback)(void* pContext, void* pArg, unsigned int nId);   // 0x00
    void* pContext;                                                      // 0x08
};

struct Table_140596C30
{
    void* pVtbl;                            // 0x00
    unsigned int** ppPages;                 // 0x08
    char pad10[0x38 - 0x10];
    Record_140596C30* pRecords;             // 0x38
    char pad40[0x50 - 0x40];
    Callback_140596C30* pCallbacksBegin;    // 0x50
    Callback_140596C30* pCallbacksEnd;      // 0x58
};

inline Record_140596C30* Lookup_140596C30(Table_140596C30* pTable, unsigned long long nId)
{
    return &pTable->pRecords[pTable->ppPages[(nId >> 8) & 0xFFF][nId & 0xFF]];
}

void sub_000000014059B0B0(Table_140596C30* pTable, unsigned int nId);   // 0x000000014059B0B0

// Runs 0x14059B0B0 for the id, calls every registered callback with (context, pArg, id) and returns the id's
// record, found through the two-level page table (page (id >> 8) & 0xFFF, slot id & 0xFF).
// 0x0000000140596C30
Record_140596C30* sub_0000000140596C30(Table_140596C30* pTable, void* pArg, unsigned int nId)
{
    sub_000000014059B0B0(pTable, nId);
    Callback_140596C30* pEnd = pTable->pCallbacksEnd;
    for (Callback_140596C30* p = pTable->pCallbacksBegin; p != pEnd; ++p)
        p->pfnCallback(p->pContext, pArg, nId);
    return Lookup_140596C30(pTable, nId);
}
