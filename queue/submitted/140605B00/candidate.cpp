struct Record_140605B00
{
    char aData[0x6B0];
};

struct Callback_140605B00
{
    void (*pfnCallback)(void* pContext, void* pArg, unsigned int nId);   // 0x00
    void* pContext;                                                      // 0x08
};

struct Table_140605B00
{
    void* pVtbl;                            // 0x00
    unsigned int** ppPages;                 // 0x08
    char pad10[0x38 - 0x10];
    Record_140605B00* pRecords;             // 0x38
    char pad40[0x50 - 0x40];
    Callback_140605B00* pCallbacksBegin;    // 0x50
    Callback_140605B00* pCallbacksEnd;      // 0x58
};

inline Record_140605B00* Lookup_140605B00(Table_140605B00* pTable, unsigned long long nId)
{
    return &pTable->pRecords[pTable->ppPages[(nId >> 8) & 0xFFF][nId & 0xFF]];
}

void sub_0000000140609F60(Table_140605B00* pTable, unsigned int nId);   // 0x0000000140609F60

// Runs 0x140609F60 for the id, calls every registered callback with (context, pArg, id) and returns the id's
// record, found through the two-level page table (page (id >> 8) & 0xFFF, slot id & 0xFF).
// 0x0000000140605B00
Record_140605B00* sub_0000000140605B00(Table_140605B00* pTable, void* pArg, unsigned int nId)
{
    sub_0000000140609F60(pTable, nId);
    Callback_140605B00* pEnd = pTable->pCallbacksEnd;
    for (Callback_140605B00* p = pTable->pCallbacksBegin; p != pEnd; ++p)
        p->pfnCallback(p->pContext, pArg, nId);
    return Lookup_140605B00(pTable, nId);
}
