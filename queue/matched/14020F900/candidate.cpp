typedef unsigned char uint8_t;

struct Record_1400DD5D0
{
    char pad00[0x50];
    uint8_t nType;                          // 0x50
    char pad51[0x54 - 0x51];
    unsigned short aLinked[3];              // 0x54
    char pad5A[0x144 - 0x5A];
};

Record_1400DD5D0* sub_00000001400DD5D0(uint8_t nVersion, int nId);   // 0x00000001400DD5D0

struct Entry_14020F900
{
    unsigned short n00;                     // 0x00
    unsigned short nId;                     // 0x02
    int n04;                                // 0x04
};

struct List_14020F900
{
    char pad00[0x1C];
    int n1C;                                // 0x1C
    char pad20[0xA8 - 0x20];
    Entry_14020F900* pEntries;              // 0xE8
    unsigned long long nEntries;            // 0xF0
};

struct Source_14020F900
{
    char pad00[0x88];
    List_14020F900* pList;                  // 0x88
};

struct Unit
{
    int type;                               // 0x00
    char pad04[0x88 - 0x04];
    void* stats;                              // 0x88
    char pad90[0x1BD - 0x90];
    unsigned char tableIndex;               // 0x1BD
};

int sub_000000014020BFF0(void* pTarget, int nKey);   // 0x000000014020BFF0
void sub_000000014020BBF0(void* pTarget, int nKey, int nValue, Record_1400DD5D0* pRecord, Unit* pUnit);   // 0x000000014020BBF0

inline bool HasType(Unit* pUnit)
{
    if (pUnit->type == 0)
        return true;
    return pUnit->type == 1;
}

// 0x000000014020F900
void sub_000000014020F900(Unit* pUnit, Source_14020F900* pSource)
{
    if (!pUnit || !pSource)
        return;

    if (!HasType(pUnit))
        return;

    List_14020F900* pList = pSource->pList;
    if (!pList || pList->n1C >= 0)
        return;

    uint8_t nVersion = pUnit->tableIndex;
    Entry_14020F900* pEnd = pList->pEntries + pList->nEntries;
    for (Entry_14020F900* pEntry = pList->pEntries; pEntry != pEnd; ++pEntry)
    {
        Record_1400DD5D0* pRecord = sub_00000001400DD5D0(nVersion, pEntry->nId);
        switch (pRecord->nType)
        {
        case 6:
        case 7:
            for (int i = 0; i < 3; ++i)
            {
                if (pRecord->aLinked[i] == 0xFFFF)
                    break;

                Record_1400DD5D0* pLinked = sub_00000001400DD5D0(nVersion, pRecord->aLinked[i]);
                int nKey = pRecord->aLinked[i] << 16;
                int nValue = sub_000000014020BFF0(pUnit->stats, nKey);
                sub_000000014020BBF0(pUnit->stats, nKey, nValue, pLinked, pUnit);
            }
            break;
        }
    }
}
