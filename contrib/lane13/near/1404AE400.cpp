struct Pair_140761FF0
{
    unsigned int nKey;
    int nValue;
};

struct Table_140761FF0
{
    Pair_140761FF0* pEntries;
    unsigned long long nCount;
};

unsigned int sub_0000000140279320(const char* szText, unsigned int nHash);   // 0x0000000140279320
int sub_0000000140761FF0(const Table_140761FF0* pTable, unsigned int nKey);   // 0x0000000140761FF0

struct RecordA_1404AE400
{
    char aUnknown00[0x28];
    int nId;                    // 0x28
    char aUnknown2C[0x1CC - 0x2C];
};

struct RecordB_1404AE400
{
    char aUnknown00[0x28];
    int nId;                    // 0x28
    char aUnknown2C[0x15C - 0x2C];
};

struct Info_1404AE400
{
    char aUnknown00[0x88];
    int nSecondId;              // 0x88
    int nThirdId;               // 0x8C
    char aUnknown90[0x1C0 - 0x90];
};

struct Globals_1404AE400
{
    char aUnknown000[0x258];
    Table_140761FF0* pInfoIndex;            // 0x258
    char aUnknown260[0x13C8 - 0x260];
    RecordA_1404AE400* pRecordsA;           // 0x13C8
    unsigned long long nRecordsA;           // 0x13D0
    char aUnknown13D8[0x13E8 - 0x13D8];
    RecordB_1404AE400* pRecordsB;           // 0x13E8
    unsigned long long nRecordsB;           // 0x13F0
    char aUnknown13F8[0x15C0 - 0x13F8];
    Info_1404AE400* pInfos;                 // 0x15C0
};

extern Globals_1404AE400* g_0000000141D259F0;   // 0x0000000141D259F0

struct Slot_1404AE400
{
    void* pValue;               // 0x00
    char aUnknown08[0x30];
};

struct Entry_1404AE400
{
    unsigned int nHash;         // 0x00
    Slot_1404AE400 aSlots[3];   // 0x08
};

struct EntryArray_1404AE400
{
    Entry_1404AE400* pData;
    unsigned long long nCount;
};

inline Entry_1404AE400* End_1404AE400(EntryArray_1404AE400* pArray)
{
    return pArray->pData + pArray->nCount;
}

inline Entry_1404AE400* Find_1404AE400(EntryArray_1404AE400* pArray, unsigned int nHash)
{
    Entry_1404AE400* pEnd = End_1404AE400(pArray);
Entry_1404AE400* pFirst = pArray->pData;
    
    Entry_1404AE400* pLast = pEnd;
    while (pFirst != pLast)
    {
        Entry_1404AE400* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nHash < nHash)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    if (pFirst != pEnd && !(nHash < pFirst->nHash)) { return pFirst; } else { 
return pEnd; }
}

struct Name_1404AE400
{
    char szName[64];
};

struct Object_1404AE400
{
    char aUnknown00[0x60];
    Name_1404AE400* pNamesA;                // 0x60
    unsigned long long nNamesA;             // 0x68
    char aUnknown70[0x78 - 0x70];
    Name_1404AE400* pNamesB;                // 0x78
    unsigned long long nNamesB;             // 0x80
    char aUnknown88[0xF8 - 0x88];
    EntryArray_1404AE400 tEntriesB;         // 0xF8
    char aUnknown108[0x118 - 0x108];
    EntryArray_1404AE400 tEntriesA;         // 0x118
};

// Finds the value stored for nId under the hashed name of entry nIndex in list A (kind 5) or list B (kind 7):
// each name has three slots, picked by matching nId against the record's id and its info's two ids.
// 0x00000001404AE400
void* sub_00000001404AE400(Object_1404AE400* pThis, int nId, int nKind, int nIndex, bool bEnabled)
{
    if (nIndex < 0 || (nKind != 5 && nKind != 7) || !bEnabled)
        return 0;

    unsigned long long nSlot = nIndex;
    const char* szName;
    int nRecordId;
    EntryArray_1404AE400* pEntries;
    Globals_1404AE400* pGlobals;
    if (nKind == 5 && nSlot < pThis->nNamesA)
    {
        pGlobals = g_0000000141D259F0;
        szName = pThis->pNamesA[nSlot].szName;
        RecordA_1404AE400* pRecord = nSlot < pGlobals->nRecordsA ? &pGlobals->pRecordsA[nSlot] : 0;
        nRecordId = pRecord->nId;
        pEntries = &pThis->tEntriesA;
    }
    else
    {
        if (nSlot >= pThis->nNamesB)
            return 0;
        pGlobals = g_0000000141D259F0;
        szName = pThis->pNamesB[nSlot].szName;
        RecordB_1404AE400* pRecord = nSlot < pGlobals->nRecordsB ? &pGlobals->pRecordsB[nSlot] : 0;
        nRecordId = pRecord->nId;
        pEntries = &pThis->tEntriesB;
    }
    if (!szName)
        return 0;

    unsigned int nHash = *szName ? sub_0000000140279320(szName + 1, (0x811C9DC5 ^ (unsigned char)*szName) * 0x1000193) : 0x811C9DC5;

    Entry_1404AE400* pFound = Find_1404AE400(pEntries, nHash);
    if (pFound == End_1404AE400(pEntries))
        return 0;

    int nInfo = sub_0000000140761FF0(pGlobals->pInfoIndex, nRecordId);
    Info_1404AE400* pInfo = nInfo >= 0 ? &pGlobals->pInfos[nInfo] : 0;
    int nWhich;
    if (nId == nRecordId)
        nWhich = 0;
    else if (nId == pInfo->nSecondId)
        nWhich = 1;
    else if (nId == pInfo->nThirdId)
        nWhich = 2;
    else
        return 0;
    return pFound->aSlots[nWhich].pValue;
}
