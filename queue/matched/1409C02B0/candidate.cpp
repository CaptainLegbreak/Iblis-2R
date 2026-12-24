struct Resource_1409BC690
{
    void* pVtable;
    void* pData;                            // 0x08
};

struct Owner_1409C5910;
void sub_00000001409C5910(Owner_1409C5910* pOwner);   // 0x00000001409C5910
void sub_00000001409ABE20(void* pTracker, Resource_1409BC690* pRef);   // 0x00000001409ABE20

struct Buffer_1409C02B0
{
    char unk0x00[0x10];
    unsigned long long nGpuAddress;         // 0x10
    char unk0x18[0x60 - 0x18];
    Resource_1409BC690* pRef;               // 0x60
};

struct Source_1409C02B0
{
    Buffer_1409C02B0* pFirst;               // 0x00
    unsigned int nFirstOffset;              // 0x08
    unsigned int nFirstSize;                // 0x0C
    Buffer_1409C02B0* pSecond;              // 0x10
    unsigned int nSecondOffset;             // 0x18
    unsigned int nSecondSize;               // 0x1C
    unsigned int nSecondStride;             // 0x20
    Buffer_1409C02B0* pThird;               // 0x28
    unsigned int nThirdOffset;              // 0x30
    unsigned int nThirdSize;                // 0x34
    unsigned int nThirdStride;              // 0x38
    Buffer_1409C02B0* pFourth;              // 0x40
    unsigned int nFourthOffset;             // 0x48
    unsigned int nFourthSize;               // 0x4C
    unsigned int nFourthStride;             // 0x50
    unsigned int nX;                        // 0x54
    unsigned int nY;                        // 0x58
    unsigned int nZ;                        // 0x5C
};

struct View2_1409C02B0
{
    unsigned long long nAddress;
    unsigned long long nSize;
};

struct View3_1409C02B0
{
    unsigned long long nAddress;
    unsigned long long nSize;
    unsigned long long nStride;
};

struct Desc_1409C02B0
{
    View2_1409C02B0 tFirst;                 // 0x00
    View3_1409C02B0 tSecond;                // 0x10
    View3_1409C02B0 tThird;                 // 0x28
    View3_1409C02B0 tFourth = {};           // 0x40
    unsigned int nX;                        // 0x58
    unsigned int nY;                        // 0x5C
    unsigned int nZ;                        // 0x60
    unsigned char aReserved[4] = {};        // 0x64
};

struct Device_1409C02B0
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03(); virtual void Slot04();
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07(); virtual void Slot08(); virtual void Slot09();
    virtual void Slot10(); virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28(); virtual void Slot29();
    virtual void Slot30(); virtual void Slot31(); virtual void Slot32(); virtual void Slot33(); virtual void Slot34();
    virtual void Slot35(); virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43(); virtual void Slot44();
    virtual void Slot45(); virtual void Slot46(); virtual void Slot47(); virtual void Slot48(); virtual void Slot49();
    virtual void Slot50(); virtual void Slot51(); virtual void Slot52(); virtual void Slot53(); virtual void Slot54();
    virtual void Slot55(); virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59();
    virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63(); virtual void Slot64();
    virtual void Slot65(); virtual void Slot66(); virtual void Slot67(); virtual void Slot68(); virtual void Slot69();
    virtual void Slot70(); virtual void Slot71(); virtual void Slot72(); virtual void Slot73(); virtual void Slot74();
    virtual void Slot75();
    virtual void Submit(const Desc_1409C02B0* pDesc);   // +0x260
};

struct Base_1409C02B0
{
    char unk0x00[0x38];
    void* pTracker;                         // 0x38
    char unk0x40[0x60 - 0x40];
    Device_1409C02B0* pDevice;              // 0x60
};

static __forceinline void Track_1409C02B0(Base_1409C02B0* pThis, Buffer_1409C02B0* pBuffer)
{
    Resource_1409BC690* pRef = pBuffer->pRef;
    if (pRef && pRef->pData)
        sub_00000001409ABE20(pThis->pTracker, pRef);
}

// A secondary-base thunk: settles the full object first, then hands the device a descriptor built from up to four
// buffer views (the fourth is optional and left zero when absent) and three counts, and tracks each buffer's
// resource when it holds data.
// 0x00000001409C02B0
void sub_00000001409C02B0(Base_1409C02B0* pThis, Source_1409C02B0* pSource)
{
    sub_00000001409C5910((Owner_1409C5910*)((char*)pThis - 0x20));
    Buffer_1409C02B0* pFirst = pSource->pFirst;
    Buffer_1409C02B0* pSecond = pSource->pSecond;
    Buffer_1409C02B0* pThird = pSource->pThird;
    Buffer_1409C02B0* pFourth = pSource->pFourth;
    Desc_1409C02B0 tDesc;
    tDesc.tFirst.nAddress = pFirst->nGpuAddress + pSource->nFirstOffset;
    tDesc.tFirst.nSize = pSource->nFirstSize;
    tDesc.tSecond.nAddress = pSecond->nGpuAddress + pSource->nSecondOffset;
    tDesc.tSecond.nSize = pSource->nSecondSize;
    tDesc.tSecond.nStride = pSource->nSecondStride;
    tDesc.tThird.nAddress = pThird->nGpuAddress + pSource->nThirdOffset;
    tDesc.tThird.nSize = pSource->nThirdSize;
    tDesc.tThird.nStride = pSource->nThirdStride;
    if (pFourth)
    {
        tDesc.tFourth.nAddress = pFourth->nGpuAddress + pSource->nFourthOffset;
        tDesc.tFourth.nSize = pSource->nFourthSize;
        tDesc.tFourth.nStride = pSource->nFourthStride;
    }
    tDesc.nX = pSource->nX;
    tDesc.nY = pSource->nY;
    tDesc.nZ = pSource->nZ;
    pThis->pDevice->Submit(&tDesc);
    if (pFourth)
        Track_1409C02B0(pThis, pFourth);
    Track_1409C02B0(pThis, pFirst);
    Track_1409C02B0(pThis, pSecond);
    Track_1409C02B0(pThis, pThird);
}
