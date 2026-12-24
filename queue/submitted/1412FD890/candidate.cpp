struct Listener_1412FD890
{
    virtual void Slot0();
    virtual void OnKey(unsigned short nKey);
    virtual void OnEvent(unsigned long long nEvent, const void* pContext);   // low dword id, high dword kind
};

struct Target_1412FD890
{
    char pad000[0x288];
    Listener_1412FD890 tListener;           // 0x288
    char pad290[0x2C0 - 0x290];
    bool bActive;                           // 0x2C0
};

struct Owner_1412FD890
{
    char pad00[0x08];
    Target_1412FD890* pTarget;              // 0x08
};

// With the flag set, marks the target active and passes the key on; otherwise sends event 0x12 when the target was
// active (clearing it) or 0x11 when it was not.
// 0x00000001412FD890
void sub_00000001412FD890(Owner_1412FD890* pThis, const bool* pFlag, const unsigned short* pKey)
{
    unsigned short nKey = *pKey;
    bool bFlag = *pFlag;
    if (bFlag)
    {
        pThis->pTarget->bActive = bFlag;
        pThis->pTarget->tListener.OnKey(nKey);
        return;
    }
    if (pThis->pTarget->bActive)
    {
        pThis->pTarget->bActive = false;
        pThis->pTarget->tListener.OnEvent(0x500000012ull, "[INTERNAL] Unbound");
        return;
    }
    pThis->pTarget->tListener.OnEvent(0x500000011ull, "[INTERNAL] Failed to bind to local port");
}
