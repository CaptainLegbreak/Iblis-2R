struct Owner_140A2DF40
{
    char pad000[0x8C0];
    void* p8C0;                  // 0x8C0
    char pad8C8[0xAC0 - 0x8C8];
    void* pAC0;                  // 0xAC0
};

struct Pair_140A2DF40
{
    void* pFirst;
    void* pSecond;
};

struct Sink_140A2DF40
{
    virtual void Slot00(); virtual void Slot08(); virtual void Slot10(); virtual void Slot18();
    virtual void Slot20(); virtual void Slot28(); virtual void Slot30(); virtual void Slot38();
    virtual void Slot40(); virtual void Slot48();
    virtual void Attach(void* pTarget, void* pExtra);            // slot 0x50
    virtual void Slot58(); virtual void Slot60(); virtual void Slot68(); virtual void Slot70();
    virtual void Slot78(); virtual void Slot80(); virtual void Slot88(); virtual void Slot90();
    virtual void Slot98(); virtual void SlotA0(); virtual void SlotA8(); virtual void SlotB0();
    virtual void SlotB8(); virtual void SlotC0(); virtual void SlotC8(); virtual void SlotD0();
    virtual void SlotD8();
    virtual void Send(int nKind, Pair_140A2DF40* pPair);         // slot 0xE0
};

struct Source_140A2DF40
{
    void* p00;
    void* pTarget;   // 0x08
};

struct Handle_0000000140A1EB40;
long sub_0000000140A1EB40(Handle_0000000140A1EB40* pThis);   // 0x0000000140A1EB40

struct State_140A2DF40
{
    void* p00;
    Owner_140A2DF40* pOwner;   // 0x08
    Sink_140A2DF40* pSink;     // 0x10
    char pad18[0x30 - 0x18];
    bool bActive;              // 0x30
    void* p38;                 // 0x38
    char pad40[0x372 - 0x40];
    bool bPending;             // 0x372
};

// 0x0000000140A2DF40
void sub_0000000140A2DF40(State_140A2DF40* pState, Source_140A2DF40* pSource)
{
    pState->pSink->Attach(pSource->pTarget, nullptr);
    pState->bActive = true;
    sub_0000000140A1EB40((Handle_0000000140A1EB40*)pState->p38);
    Owner_140A2DF40* pOwner = pState->pOwner;
    Pair_140A2DF40 tPair;
    tPair.pFirst = pOwner->pAC0;
    tPair.pSecond = pOwner->p8C0;
    pState->pSink->Send(2, &tPair);
    pState->bPending = false;
}
