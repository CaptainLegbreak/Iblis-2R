struct Pair_1407D2F30
{
    unsigned int nKey;
    int nValue;
};

struct Table_1407D2F30
{
    Pair_1407D2F30* pEntries;
    unsigned long long nCount;
};

unsigned int sub_00000001402C2400(const char* szText, unsigned int nHash);   // 0x00000001402C2400
int sub_00000001407D2F30(const Table_1407D2F30* pTable, unsigned int nKey);   // 0x00000001407D2F30

struct RecordA_14051C780
{
    char aUnknown00[0x28];
    int nId;                    // 0x28
    char aUnknown2C[0x1CC - 0x2C];
};

struct RecordB_14051C780
{
    char aUnknown00[0x28];
    int nId;                    // 0x28
    char aUnknown2C[0x15C - 0x2C];
};

struct Info_14051C780
{
    char aUnknown00[0x88];
    int nSecondId;              // 0x88
    int nThirdId;               // 0x8C
    char aUnknown90[0x1C0 - 0x90];
};

struct Globals_14051C780
{
    char aUnknown000[0x258];
    Table_1407D2F30* pInfoIndex;            // 0x258
    char aUnknown260[0x13C8 - 0x260];
    RecordA_14051C780* pRecordsA;           // 0x13C8
    unsigned long long nRecordsA;           // 0x13D0
    char aUnknown13D8[0x13E8 - 0x13D8];
    RecordB_14051C780* pRecordsB;           // 0x13E8
    unsigned long long nRecordsB;           // 0x13F0
    char aUnknown13F8[0x15C0 - 0x13F8];
    Info_14051C780* pInfos;                 // 0x15C0
};

extern Globals_14051C780* g_0000000141E14C70;   // 0x0000000141E14C70

struct Slot_14051C780
{
    void* pValue;               // 0x00
    char aUnknown08[0x30];
};

struct Entry_14051C780
{
    unsigned int nHash;         // 0x00
    Slot_14051C780 aSlots[3];   // 0x08
};

struct EntryArray_14051C780
{
    Entry_14051C780* pData;
    unsigned long long nCount;
};

inline Entry_14051C780* End_14051C780(EntryArray_14051C780* pArray)
{
    return pArray->pData + pArray->nCount;
}

inline Entry_14051C780* Find_14051C780(EntryArray_14051C780* pArray, unsigned int nHash)
{
    Entry_14051C780* pEnd = End_14051C780(pArray);
Entry_14051C780* pFirst = pArray->pData;
    
    Entry_14051C780* pLast = pEnd;
    while (pFirst != pLast)
    {
        Entry_14051C780* pMid = pFirst + (pLast - pFirst) / 2;
        if (pMid->nHash < nHash)
            pFirst = pMid + 1;
        else
            pLast = pMid;
    }
    if (pFirst != pEnd && !(nHash < pFirst->nHash)) { return pFirst; } else { 
return pEnd; }
}

struct Name_14051C780
{
    char szName[64];
};

struct Object_14051C780
{
    char aUnknown00[0x60];
    Name_14051C780* pNamesA;                // 0x60
    unsigned long long nNamesA;             // 0x68
    char aUnknown70[0x78 - 0x70];
    Name_14051C780* pNamesB;                // 0x78
    unsigned long long nNamesB;             // 0x80
    char aUnknown88[0xF8 - 0x88];
    EntryArray_14051C780 tEntriesB;         // 0xF8
    char aUnknown108[0x118 - 0x108];
    EntryArray_14051C780 tEntriesA;         // 0x118
};

// Finds the value stored for nId under the hashed name of entry nIndex in list A (kind 5) or list B (kind 7):
// each name has three slots, picked by matching nId against the record's id and its info's two ids.
// 0x000000014051C780
void* sub_000000014051C780(Object_14051C780* pThis, int nId, int nKind, int nIndex, bool bEnabled)
{
    if (nIndex < 0 || (nKind != 5 && nKind != 7) || !bEnabled)
        return 0;

    unsigned long long nSlot = nIndex;
    const char* szName;
    int nRecordId;
    EntryArray_14051C780* pEntries;
    Globals_14051C780* pGlobals;
    if (nKind == 5 && nSlot < pThis->nNamesA)
    {
        pGlobals = g_0000000141E14C70;
        szName = pThis->pNamesA[nSlot].szName;
        RecordA_14051C780* pRecord = nSlot < pGlobals->nRecordsA ? &pGlobals->pRecordsA[nSlot] : 0;
        nRecordId = pRecord->nId;
        pEntries = &pThis->tEntriesA;
    }
    else
    {
        if (nSlot >= pThis->nNamesB)
            return 0;
        pGlobals = g_0000000141E14C70;
        szName = pThis->pNamesB[nSlot].szName;
        RecordB_14051C780* pRecord = nSlot < pGlobals->nRecordsB ? &pGlobals->pRecordsB[nSlot] : 0;
        nRecordId = pRecord->nId;
        pEntries = &pThis->tEntriesB;
    }
    if (!szName)
        return 0;

    unsigned int nHash = *szName ? sub_00000001402C2400(szName + 1, (0x811C9DC5 ^ (unsigned char)*szName) * 0x1000193) : 0x811C9DC5;

    Entry_14051C780* pFound = Find_14051C780(pEntries, nHash);
    if (pFound == End_14051C780(pEntries))
        return 0;

    int nInfo = sub_00000001407D2F30(pGlobals->pInfoIndex, nRecordId);
    Info_14051C780* pInfo = nInfo >= 0 ? &pGlobals->pInfos[nInfo] : 0;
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
