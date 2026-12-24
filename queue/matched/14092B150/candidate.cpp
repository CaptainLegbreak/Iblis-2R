void sub_000000014090DBF0(void* pTarget, void* pArg, unsigned char nState); // 0x000000014090DBF0
// iblis: differs the third argument is a state value (1 and 9 here), not a flag

struct Resource_14092B150
{
    void* pVtbl;   // 0x00
    void* pHandle; // 0x08
};

struct Context_14092B150
{
    char unk0x00[0x30];
    void* pFirst;               // 0x30
    Resource_14092B150* pColor; // 0x38
    Resource_14092B150* pDepth; // 0x40
};

struct Owner_14092B150
{
    void* pVtbl;                 // 0x00
    Context_14092B150* pContext; // 0x08
};

static __forceinline void NextState_14092B150(unsigned char& nState);

struct Aspect_14092B150
{
    unsigned char bUsed;  // 0x00
    unsigned char nState; // 0x01

    __forceinline void Use()
    {
        bUsed = 1;
        NextState_14092B150(nState);
    }
};

struct Entry_14092B150
{
    void* pHandle; // 0x00
    char unk0x08[0x10 - 0x08];
    Aspect_14092B150 tDepth; // 0x10
    char unk0x12[0x28 - 0x12];
    Aspect_14092B150 tStencil; // 0x28
    char unk0x2A[0x30 - 0x2A];
};

struct Batch_14092B150
{
    unsigned int nCount; // 0x000
    char unk0x004[0x10 - 0x04];
    Entry_14092B150* pDepth; // 0x010
    char unk0x018[0x30 - 0x18];
    Entry_14092B150 aColor[8]; // 0x030
    Entry_14092B150 tDepth;    // 0x1B0
};

struct Device_14092B150
{
    virtual void Slot00();
    void* apSlots[0];
};

struct CommandList_14092B150
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Flush(void* pArg); // +0x2C8
};

struct Recorder_14092B150
{
    char unk0x00[0x20];
    CommandList_14092B150 tList; // 0x20
};

struct Holder_14092B150
{
    void* pVtbl;                   // 0x00
    Recorder_14092B150* pRecorder; // 0x08
};

struct Target_14092B150
{
    Holder_14092B150* pHolder; // 0x00
};

static __forceinline void NextState_14092B150(unsigned char& nState)
{
    if (nState == 2) nState = 3; else nState = 1;
}

static __forceinline void AddColor_14092B150(Batch_14092B150* pBatch, void* pHandle)
{
    Entry_14092B150& tColor = pBatch->aColor[pBatch->nCount++];
    tColor.pHandle = pHandle;
    NextState_14092B150(tColor.tDepth.nState);
}

static __forceinline void SetDepth_14092B150(Batch_14092B150* pBatch, void* pHandle)
{
    if (!pBatch->pDepth)
        pBatch->pDepth = &pBatch->tDepth;
    Entry_14092B150* pDepth = &pBatch->tDepth;
    pDepth->pHandle = pHandle;
    pDepth->tDepth.Use();
}

static __forceinline void SetStencil_14092B150(Batch_14092B150* pBatch, void* pHandle)
{
    if (!pBatch->pDepth)
        pBatch->pDepth = &pBatch->tDepth;
    struct W_pDepth_1
    {
        Entry_14092B150* v;
    };
    W_pDepth_1 w_pDepth;
    w_pDepth.v = &pBatch->tDepth;
    Entry_14092B150*& pDepth = w_pDepth.v;
    pDepth->pHandle = pHandle;
    pDepth->tStencil.Use();
}

// Prepares the owner's render targets on the given target, then records the color target and the depth target
// (depth and stencil) in the batch, each moving to its next state, and flushes the target's command list.
// 0x000000014092B150
void sub_000000014092B150(Owner_14092B150* pOwner, Target_14092B150* pTarget, Batch_14092B150* pBatch)
{
    sub_000000014090DBF0(pOwner->pContext->pFirst, pTarget, 1);
    sub_000000014090DBF0(pOwner->pContext->pColor, pTarget, 9);
    AddColor_14092B150(pBatch, pOwner->pContext->pColor->pHandle);
    SetDepth_14092B150(pBatch, pOwner->pContext->pDepth->pHandle);
    SetStencil_14092B150(pBatch, pOwner->pContext->pDepth->pHandle);
    pTarget->pHolder->pRecorder->tList.Flush(0);
}
