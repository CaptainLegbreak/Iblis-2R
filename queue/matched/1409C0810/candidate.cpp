// 0x00000001409C0810  lane 2r-djd1
// Same shape as the submitted 0x1409BB330, for a state whose pending flag sits at +0x392.
struct Owner_1409C0810
{
    char pad000[0x8C0];
    void* p8C0;                  // 0x8C0
    char pad8C8[0xAC0 - 0x8C8];
    void* pAC0;                  // 0xAC0
};

struct Pair_1409C0810
{
    void* pFirst;
    void* pSecond;
};

struct Sink_1409C0810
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
    virtual void Send(int nKind, Pair_1409C0810* pPair);         // slot 0xE0
};

struct Source_1409C0810
{
    void* p00;
    void* pTarget;   // 0x08
};

struct Handle_00000001409ABF30;
long sub_00000001409ABF30(Handle_00000001409ABF30* pThis);   // 0x00000001409ABF30

struct State_1409C0810
{
    void* p00;
    Owner_1409C0810* pOwner;   // 0x08
    Sink_1409C0810* pSink;     // 0x10
    char pad18[0x30 - 0x18];
    bool bActive;              // 0x30
    void* p38;                 // 0x38
    char pad40[0x392 - 0x40];
    bool bPending;             // 0x392
};

// 0x00000001409C0810
void sub_00000001409C0810(State_1409C0810* pState, Source_1409C0810* pSource)
{
    pState->pSink->Attach(pSource->pTarget, nullptr);
    pState->bActive = true;
    sub_00000001409ABF30((Handle_00000001409ABF30*)pState->p38);
    Owner_1409C0810* pOwner = pState->pOwner;
    Pair_1409C0810 tPair;
    tPair.pFirst = pOwner->pAC0;
    tPair.pSecond = pOwner->p8C0;
    pState->pSink->Send(2, &tPair);
    pState->bPending = false;
}
