void sub_000000014090DBF0(void* pTarget, void* pArg, unsigned char nState); // 0x000000014090DBF0
// iblis: differs the third argument is a state value (1 and 9 here), not a flag

struct Resource_140928E50
{
    void* pVtbl;   // 0x00
    void* pHandle; // 0x08
};

struct Context_140928E50
{
    char unk0x00[0x28];
    Resource_140928E50* pColor; // 0x28
    Resource_140928E50* pDepth; // 0x30
};

struct Owner_140928E50
{
    void* pVtbl;                 // 0x00
    Context_140928E50* pContext; // 0x08
};

static __forceinline void NextState_140928E50(unsigned char& nState);

struct Aspect_140928E50
{
    unsigned char bUsed;  // 0x00
    unsigned char nState; // 0x01

    __forceinline void Use()
    {
        bUsed = 1;
        NextState_140928E50(nState);
    }
};

struct Color_140928E50 { float r, g, b, a; };
struct Entry_140928E50
{
    void* pHandle; // 0x00
    char unk0x08[0x10 - 0x08];
    Aspect_140928E50 tDepth; // 0x10
    char unk0x12[0x20 - 0x12];
    union
    {
        Color_140928E50 tClear;                // 0x20: a color target's clear color
        struct
        {
            char unk0x20[8];
            Aspect_140928E50 tStencil;  // 0x28
        };
    };
};

struct Batch_140928E50
{
    unsigned int nCount; // 0x000
    char unk0x004[0x10 - 0x04];
    Entry_140928E50* pDepth; // 0x010
    char unk0x018[0x30 - 0x18];
    Entry_140928E50 aColor[8]; // 0x030
    Entry_140928E50 tDepth;    // 0x1B0
};

struct Device_140928E50
{
    virtual void Slot00();
    void* apSlots[0];
};

struct CommandList_140928E50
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

struct Recorder_140928E50
{
    char unk0x00[0x20];
    CommandList_140928E50 tList; // 0x20
};

struct Holder_140928E50
{
    void* pVtbl;                   // 0x00
    Recorder_140928E50* pRecorder; // 0x08
};

struct Target_140928E50
{
    Holder_140928E50* pHolder; // 0x00
};

static __forceinline void NextState_140928E50(unsigned char& nState)
{
    if (nState == 2) nState = 3; else nState = 1;
}

static __forceinline void AddColor_140928E50(Batch_140928E50* pBatch, void* pHandle)
{
    Entry_140928E50& tColor = pBatch->aColor[pBatch->nCount++];
    tColor.pHandle = pHandle;
    tColor.tDepth.bUsed = 2;
    tColor.tClear = Color_140928E50{};
    NextState_140928E50(tColor.tDepth.nState);
}

static __forceinline void SetDepth_140928E50(Batch_140928E50* pBatch, void* pHandle)
{
    if (!pBatch->pDepth)
        pBatch->pDepth = &pBatch->tDepth;
    Entry_140928E50* pDepth = &pBatch->tDepth;
    pDepth->pHandle = pHandle;
    pDepth->tDepth.Use();
}

static __forceinline void SetStencil_140928E50(Batch_140928E50* pBatch, void* pHandle)
{
    if (!pBatch->pDepth)
        pBatch->pDepth = &pBatch->tDepth;
    struct W_pDepth_1
    {
        Entry_140928E50* v;
    };
    W_pDepth_1 w_pDepth;
    w_pDepth.v = &pBatch->tDepth;
    Entry_140928E50*& pDepth = w_pDepth.v;
    pDepth->pHandle = pHandle;
    pDepth->tStencil.Use();
}

// Prepares the owner's color target on the given target, then records it (cleared to nothing) and the depth target
// (depth and stencil) in the batch, each moving to its next state, and flushes the target's command list.
// 0x0000000140928E50
void sub_0000000140928E50(Owner_140928E50* pOwner, Target_140928E50* pTarget, Batch_140928E50* pBatch)
{
    sub_000000014090DBF0(pOwner->pContext->pColor, pTarget, 9);
    AddColor_140928E50(pBatch, pOwner->pContext->pColor->pHandle);
    SetDepth_140928E50(pBatch, pOwner->pContext->pDepth->pHandle);
    SetStencil_140928E50(pBatch, pOwner->pContext->pDepth->pHandle);
    pTarget->pHolder->pRecorder->tList.Flush(0);
}
