char* sub_0000000140C865A0(char* szString);   // 0x0000000140C865A0

struct Slot_0000000140C86520
{
    char aData[0x20];
};

struct Object_0000000140C86520
{
    unsigned long long nFirst;       // +0x00
    unsigned long long nCapacity;    // +0x08
    unsigned long long aZero[6];     // +0x10
    Slot_0000000140C86520 aSlots[5]; // +0x40
    bool bFlag;                      // +0xE0
    int nValue;                      // +0xE4
};

// 0x0000000140C86520
Object_0000000140C86520* sub_0000000140C86520(Object_0000000140C86520* pThis)
{
    pThis->nCapacity = 5;
    pThis->nFirst = 0;
    pThis->aZero[0] = 0;
    pThis->aZero[1] = 0;
    pThis->aZero[2] = 0;
    Slot_0000000140C86520* pSlot = pThis->aSlots;
    pThis->aZero[3] = 0;
    pThis->aZero[4] = 0;
    pThis->aZero[5] = 0;

    for (unsigned long long nCount = 5; nCount; --nCount, ++pSlot)
        sub_0000000140C865A0((char*)pSlot);
    pThis->bFlag = false;
    pThis->nValue = 0;
    return pThis;
}
