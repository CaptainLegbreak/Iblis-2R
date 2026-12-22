extern const char g_000000014179D010[];   // 0x000000014179D010

struct Info_140D25B60
{
    char pad00[0x0A];
    bool bEnabled;                          // 0x0A
};

struct Owner_140D25B60
{
    char pad00[0xA8];
    void* pHandler;                         // 0xA8
};

// What a state change hands to listeners.
struct StateArgs_140D25B60
{
    bool bNotActive;                        // 0x00
    bool bActiveChanged;                    // 0x01
    unsigned char nState;                   // 0x02
    bool bHandled;                          // 0x03
    void* pCause;                           // 0x08
    unsigned char nOldState;                // 0x10
};

struct StateEvent_140D25B60
{
    const void* pType;                      // 0x00
    StateArgs_140D25B60 tArgs;              // 0x08
};

struct Element_140D25B60
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void OnStateChanged(bool bOpen);                    // 0x18
    virtual void OnParentOpened(bool bOpen);                    // 0x20
    virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot0A(); virtual void Slot0B();
    virtual void Slot0C(); virtual void Slot0D(); virtual void Slot0E();
    virtual void Dispatch(StateEvent_140D25B60* pEvent);        // 0x78

    unsigned char nKind;                    // 0x08
    Info_140D25B60* pInfo;                  // 0x10
    char pad18[0x28 - 0x18];
    unsigned char nState;                   // 0x28
    Element_140D25B60* pChild;              // 0x30
    Owner_140D25B60* pOwner;                // 0x38

    void SetState(unsigned char nNewState, bool bPropagate, void* pCause);
};

// Moves the element to a new state (2 is the active one), tells listeners what changed, then updates itself or its
// child.
// 0x0000000140D25B60
void Element_140D25B60::SetState(unsigned char nNewState, bool bPropagate, void* pCause)
{
    unsigned char nOldState = nState;
    if (nNewState == nOldState || !pOwner)
        return;
    nState = nNewState;
    StateArgs_140D25B60 tArgs;
    tArgs.bNotActive = nNewState != 2;
    tArgs.bActiveChanged = nNewState == 2 || nOldState == 2;
    tArgs.nState = nNewState;
    tArgs.bHandled = nKind == 1 && pInfo && pInfo->bEnabled && pOwner->pHandler;
    tArgs.pCause = pCause;
    tArgs.nOldState = nOldState;
    StateEvent_140D25B60 tEvent = { g_000000014179D010, tArgs };
    Dispatch(&tEvent);
    if (pChild)
    {
        if (pChild->nState == 2)
            OnStateChanged(nState == 1);
        if (bPropagate)
            pChild->OnParentOpened(true);
    }
    else
        OnStateChanged(nState == 1);
}
