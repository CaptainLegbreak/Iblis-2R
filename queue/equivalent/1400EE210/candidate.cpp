#pragma pack(push, 1)
struct Record_1400EE210
{
    char aUnk000[0x98];
    unsigned char nValue;                       // 0x98
    char aUnk099[0xBB - 0x99];
    int nAlternateId;                           // 0xBB
    char aUnk0BF[0x138 - 0xBF];
};

struct Unit_1400EE210
{
    char aUnk00[0x4];
    int nClassId;                               // 0x04
    char aUnk08[0xC - 0x8];
    void* pOwner;                               // 0x0C
    char aUnk14[0x3C - 0x14];
    int nMode;                                  // 0x3C
    char aUnk40[0x4A - 0x40];
    int bUpdated;                               // 0x4A
};
#pragma pack(pop)

struct Tables_1400EE210
{
    char aUnk000[0x518];
    Record_1400EE210* pRecords;                 // 0x518
    int nRecords;                               // 0x520
};

extern Tables_1400EE210* g_0000000141D259F0;   // 0x0000000141D259F0
extern bool g_0000000141C79046;   // 0x0000000141C79046

// Argument 3 is unused (LTCG drops its setup); what the caller passed there is not known.
void sub_00000001400F0710(void* pOwner, int nArg1, void* pUnused2, int nValue);   // 0x00000001400F0710

inline Record_1400EE210* GetRecord_1400EE210(int nId)
{
    Tables_1400EE210* pTables = g_0000000141D259F0;
    int nRecords = pTables->nRecords;
    if (!nRecords || nId < 0 || nId >= nRecords)
        return nullptr;
    Record_1400EE210* pRecord = &pTables->pRecords[nId];
    if (g_0000000141C79046)
    {
        int nAlternateId = pRecord->nAlternateId;
        if (nAlternateId > 0 && nAlternateId < nRecords)
            pRecord = &pTables->pRecords[nAlternateId];
    }
    return pRecord;
}

// Marks the unit updated and, when its record's value is set and the unit is in mode 1, hands the value to the owner.
// 0x00000001400EE210
void sub_00000001400EE210(Unit_1400EE210* pUnit)
{
    Record_1400EE210* pRecord = GetRecord_1400EE210(pUnit->nClassId);
    pUnit->bUpdated = 1;
    unsigned char nValue = pRecord->nValue;
    if (nValue && pUnit->nMode == 1)
        sub_00000001400F0710(pUnit->pOwner, 0, pRecord, nValue);
}
