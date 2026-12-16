struct Desc_140A2EFA0
{
    char unk0x00[0x24];
    unsigned int nLow : 4;          // 0x24
    unsigned int nType : 8;
    unsigned int nMid : 15;
    unsigned int nMode : 3;
    unsigned int nHigh : 2;
};

struct Slot_140A2EFA0
{
    Desc_140A2EFA0* pDesc;          // 0x00
    char unk0x08[0x28];
};

struct Info_140A2EFA0
{
    unsigned int nCount;            // 0x00
    unsigned char aTypes[8];        // 0x04
    unsigned char nExtraType;       // 0x0C
    unsigned char nMode;            // 0x0D

    Info_140A2EFA0() : nCount(0), aTypes(), nExtraType(0), nMode(0) {}
};

struct Owner_140A2EFA0
{
    char unk0x000[0x1C8];
    unsigned int nCount;            // 0x1C8
    char unk0x1CC[4];
    Slot_140A2EFA0 aSlots[8];       // 0x1D0
    Slot_140A2EFA0 tExtra;          // 0x350
    char unk0x380[0x10];
    bool bHasExtra;                 // 0x390
};

// Fills pInfo with the slot count, each slot's type byte, the extra slot's type when present, and the mode of the
// last slot read.
// 0x0000000140A2EFA0
void sub_0000000140A2EFA0(Owner_140A2EFA0* pThis, Info_140A2EFA0* pInfo)
{
    *pInfo = Info_140A2EFA0();
    pInfo->nCount = pThis->nCount;
    for (unsigned int i = 0; i < pThis->nCount; ++i)
    {
        Desc_140A2EFA0* pDesc = pThis->aSlots[i].pDesc;
        pInfo->aTypes[i] = pDesc->nType;
        pInfo->nMode = pDesc->nMode;
    }
    if (pThis->bHasExtra)
    {
        Desc_140A2EFA0* pDesc = pThis->tExtra.pDesc;
        pInfo->nExtraType = pDesc->nType;
        pInfo->nMode = pDesc->nMode;
    }
}
