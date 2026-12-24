struct Desc_1409C17A0
{
    char unk0x00[0x24];
    unsigned int nLow : 4;          // 0x24
    unsigned int nType : 8;
    unsigned int nMid : 15;
    unsigned int nMode : 3;
    unsigned int nHigh : 2;
};

struct Slot_1409C17A0
{
    Desc_1409C17A0* pDesc;          // 0x00
    char unk0x08[0x28];
};

struct Info_1409C17A0
{
    unsigned int nCount;            // 0x00
    unsigned char aTypes[8];        // 0x04
    unsigned char nExtraType;       // 0x0C
    unsigned char nMode;            // 0x0D

    Info_1409C17A0() : nCount(0), aTypes(), nExtraType(0), nMode(0) {}
};

struct Owner_1409C17A0
{
    char unk0x000[0x1E8];
    unsigned int nCount;            // 0x1E8
    char unk0x1EC[4];
    Slot_1409C17A0 aSlots[8];       // 0x1F0
    Slot_1409C17A0 tExtra;          // 0x370
    char unk0x3A0[0x10];
    bool bHasExtra;                 // 0x3B0
};

// Fills pInfo with the slot count, each slot's type byte, the extra slot's type when present, and the mode of the
// last slot read.
// 0x00000001409C17A0
void sub_00000001409C17A0(Owner_1409C17A0* pThis, Info_1409C17A0* pInfo)
{
    *pInfo = Info_1409C17A0();
    pInfo->nCount = pThis->nCount;
    for (unsigned int i = 0; i < pThis->nCount; ++i)
    {
        Desc_1409C17A0* pDesc = pThis->aSlots[i].pDesc;
        pInfo->aTypes[i] = pDesc->nType;
        pInfo->nMode = pDesc->nMode;
    }
    if (pThis->bHasExtra)
    {
        Desc_1409C17A0* pDesc = pThis->tExtra.pDesc;
        pInfo->nExtraType = pDesc->nType;
        pInfo->nMode = pDesc->nMode;
    }
}
