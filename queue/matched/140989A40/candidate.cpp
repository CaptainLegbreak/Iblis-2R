struct Inner_140989A40
{
    char pad00[0x08];
    void* pHandle;                          // 0x08
};

struct Middle_140989A40
{
    char pad00[0x38];
    Inner_140989A40* pInner;                // 0x38
};

struct Self_140989A40
{
    char pad00[0x08];
    Middle_140989A40* pMiddle;              // 0x08
};

struct Entry_140989A40
{
    void* pHandle;                          // 0x00
    char pad08[0x08];
    unsigned char nKindA;                   // 0x10
    unsigned char nStateA;                  // 0x11
    char pad12[0x16];
    unsigned char nKindB;                   // 0x28
    unsigned char nStateB;                  // 0x29
    char pad2A[0x0E];
    unsigned char bFlag;                    // 0x38
};

struct Target_140989A40
{
    char pad00[0x10];
    Entry_140989A40* pEntry;                // 0x10
    char pad18[0x1B0 - 0x18];
    Entry_140989A40 entry;                  // 0x1B0
};

struct Sink_140989A40
{
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55();
    virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59();
    virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63();
    virtual void Slot64(); virtual void Slot65(); virtual void Slot66(); virtual void Slot67();
    virtual void Slot68(); virtual void Slot69(); virtual void Slot70(); virtual void Slot71();
    virtual void Slot72(); virtual void Slot73(); virtual void Slot74(); virtual void Slot75();
    virtual void Slot76(); virtual void Slot77(); virtual void Slot78(); virtual void Slot79();
    virtual void Slot80(); virtual void Slot81(); virtual void Slot82(); virtual void Slot83();
    virtual void Slot84(); virtual void Slot85(); virtual void Slot86(); virtual void Slot87();
    virtual void Slot88();
    virtual void Notify(unsigned char nCode);   // 0x2C8
};

struct Holder_140989A40
{
    char pad00[0x20];
    Sink_140989A40 sink;                    // 0x20
};

struct Owner_140989A40
{
    char pad00[0x08];
    Holder_140989A40* pHolder;              // 0x08
};

struct Source_140989A40
{
    Owner_140989A40* pOwner;                // 0x00
};

inline Entry_140989A40* GetEntry_140989A40(Target_140989A40* pTarget)
{
    if (!pTarget->pEntry)
        pTarget->pEntry = &pTarget->entry;
    return &pTarget->entry;
}

inline unsigned char NextState_140989A40(unsigned char nState)
{
    return nState != 2 ? 1 : 3;
}

// Points both halves of the target's inline entry at the owner's handle, marks them, then notifies the source.
// 0x0000000140989A40
void sub_0000000140989A40(Self_140989A40* pSelf, Source_140989A40* pSource, Target_140989A40* pTarget)
{
    void* pHandle = pSelf->pMiddle->pInner->pHandle;
    Entry_140989A40* pEntry = GetEntry_140989A40(pTarget);
    pEntry->pHandle = pHandle;
    [&]() { pEntry->nKindA = 1; }();
    pEntry->nStateA = NextState_140989A40(pEntry->nStateA);
    pHandle = pSelf->pMiddle->pInner->pHandle;
    pEntry = GetEntry_140989A40(pTarget);
    pEntry->pHandle = pHandle;
    pEntry->nKindB = 2;
    pEntry->bFlag = 0;
    pEntry->nStateB = NextState_140989A40(pEntry->nStateB);
    pSource->pOwner->pHolder->sink.Notify(2);
}
