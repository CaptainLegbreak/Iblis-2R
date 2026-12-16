struct Desc_140A32290
{
    char unk0x00[0x24];
    unsigned int nLow : 4;          // 0x24
    unsigned int nType : 8;
    unsigned int nMid : 15;
    unsigned int nMode : 3;
    unsigned int nHigh : 2;
};

struct Slot_140A32290
{
    Desc_140A32290* pDesc;          // 0x00
    char unk0x08[0x28];
};

struct Info_140A32290
{
    unsigned int nCount;            // 0x00
    unsigned char aTypes[8];        // 0x04
    unsigned char nExtraType;       // 0x0C
    unsigned char nMode;            // 0x0D

    Info_140A32290() : nCount(0), aTypes(), nExtraType(0), nMode(0) {}
};

struct Owner_140A32290
{
    char unk0x000[0x1A8];
    unsigned int nCount;            // 0x1A8
    char unk0x1AC[4];
    Slot_140A32290 aSlots[8];       // 0x1B0
    Slot_140A32290 tExtra;          // 0x330
    char unk0x360[0x10];
    bool bHasExtra;                 // 0x370
};

// Fills pInfo with the slot count, each slot's type byte, the extra slot's type when present, and the mode of the
// last slot read.
// 0x0000000140A32290
void sub_0000000140A32290(Owner_140A32290* pThis, Info_140A32290* pInfo)
{
    *pInfo = Info_140A32290();
    pInfo->nCount = pThis->nCount;
    for (unsigned int i = 0; i < pThis->nCount; ++i)
    {
        Desc_140A32290* pDesc = pThis->aSlots[i].pDesc;
        pInfo->aTypes[i] = pDesc->nType;
        pInfo->nMode = pDesc->nMode;
    }
    if (pThis->bHasExtra)
    {
        Desc_140A32290* pDesc = pThis->tExtra.pDesc;
        pInfo->nExtraType = pDesc->nType;
        pInfo->nMode = pDesc->nMode;
    }
}
