// Validates a 0xE8-byte request record against its type and the owner's index limit, then copies it into
// the object and resets the object's pending state. Returns 0 on success, 0x25 for a bad record, 0x4D
// when a type-0 record's index is past the owner's limit.

struct Record_140D17CA0
{
    char aUnk0x00[0x24];
    int nIndex;                         // 0x24
    char aUnk0x28[0x84];
    int nType;                          // 0xAC
    char aUnk0xB0[0x38];
};

struct Owner_140D17CA0
{
    char aUnk0x000[0x7D0];
    volatile int nLimit;                // 0x7D0  read once before the type switch, as the original does
};

struct Object_140D17CA0
{
    char aUnk0x000[0x28];
    Owner_140D17CA0* pOwner;            // 0x28
    char aUnk0x030[0x18];
    unsigned short nSlot;               // 0x48
    char aUnk0x04A[0x5C];
    unsigned short nCount;              // 0xA6
    char aUnk0x0A8[0x0E];
    unsigned short nPending;            // 0xB6
    Record_140D17CA0 record;            // 0xB8
    char aUnk0x1A0[0x1C];
    int nTimer;                         // 0x1BC
    unsigned int nFlags;                // 0x1C0
};

// 0x0000000140D17CA0
int sub_0000000140D17CA0(Object_140D17CA0* pObject, const Record_140D17CA0* pRecord)
{
    if (!pRecord)
        return 0x25;
    int nIndex = pRecord->nIndex;
    if (nIndex < 0)
        return 0x25;

    int nLimit = pObject->pOwner->nLimit;
    switch (pRecord->nType)
    {
    case 0:
        if (nIndex > nLimit)
            return 0x4D;
        break;
    case 1: case 2: case 3: case 4: case 5: case 6: case 7: case 8: case 9:
        if (nIndex == 0)
            return 0x25;
        break;
    case 10: case 11: case 13:
        break;
    case 12:
        if (nIndex != 0)
            return 0x25;
        break;
    default:
        return 0x25;
    }

    pObject->record = *pRecord;
    pObject->nFlags &= ~0x22u;
    pObject->nTimer = 0;
    pObject->nSlot = 0xFFFF;
    pObject->nCount = 0;
    pObject->nPending = 0;
    return 0;
}
