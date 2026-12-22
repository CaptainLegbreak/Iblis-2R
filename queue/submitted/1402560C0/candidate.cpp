typedef unsigned char uint8_t;

struct Record_1400F94C0
{
    char pad00[0x50];
    uint8_t nType;                          // 0x50
    char pad51[0x54 - 0x51];
    unsigned short aLinked[3];              // 0x54
    char pad5A[0x144 - 0x5A];
};

Record_1400F94C0* sub_00000001400F94C0(uint8_t nVersion, int nId);   // 0x00000001400F94C0

struct Entry_1402560C0
{
    unsigned short n00;                     // 0x00
    unsigned short nId;                     // 0x02
    int n04;                                // 0x04
};

struct List_1402560C0
{
    char pad00[0x1C];
    int n1C;                                // 0x1C
    char pad20[0xE8 - 0x20];
    Entry_1402560C0* pEntries;              // 0xE8
    unsigned long long nEntries;            // 0xF0
};

struct Source_1402560C0
{
    char pad00[0x88];
    List_1402560C0* pList;                  // 0x88
};

struct Unit
{
    int type;                               // 0x00
    char pad04[0x88 - 0x04];
    void* stats;                              // 0x88
    char pad90[0x1BD - 0x90];
    unsigned char tableIndex;               // 0x1BD
};

int sub_0000000140251640(void* pTarget, int nKey);   // 0x0000000140251640
void sub_0000000140251160(void* pTarget, int nKey, int nValue, Record_1400F94C0* pRecord, Unit* pUnit);   // 0x0000000140251160

inline bool HasType(Unit* pUnit)
{
    if (pUnit->type == 0)
        return true;
    return pUnit->type == 1;
}

// 0x00000001402560C0
void sub_00000001402560C0(Unit* pUnit, Source_1402560C0* pSource)
{
    if (!pUnit || !pSource)
        return;

    if (!HasType(pUnit))
        return;

    List_1402560C0* pList = pSource->pList;
    if (!pList || pList->n1C >= 0)
        return;

    uint8_t nVersion = pUnit->tableIndex;
    Entry_1402560C0* pEnd = pList->pEntries + pList->nEntries;
    for (Entry_1402560C0* pEntry = pList->pEntries; pEntry != pEnd; ++pEntry)
    {
        Record_1400F94C0* pRecord = sub_00000001400F94C0(nVersion, pEntry->nId);
        switch (pRecord->nType)
        {
        case 6:
        case 7:
            for (int i = 0; i < 3; ++i)
            {
                if (pRecord->aLinked[i] == 0xFFFF)
                    break;

                Record_1400F94C0* pLinked = sub_00000001400F94C0(nVersion, pRecord->aLinked[i]);
                int nKey = pRecord->aLinked[i] << 16;
                int nValue = sub_0000000140251640(pUnit->stats, nKey);
                sub_0000000140251160(pUnit->stats, nKey, nValue, pLinked, pUnit);
            }
            break;
        }
    }
}
