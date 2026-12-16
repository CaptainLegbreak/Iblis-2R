struct Listener_14138C2B0
{
    virtual void Slot0();
    virtual void OnKey(unsigned short nKey);
    virtual void OnEvent(unsigned long long nEvent, const void* pContext);   // low dword id, high dword kind
};

struct Target_14138C2B0
{
    char pad000[0x288];
    Listener_14138C2B0 tListener;           // 0x288
    char pad290[0x2B8 - 0x290];
    bool bActive;                           // 0x2B8
};

struct Owner_14138C2B0
{
    char pad00[0x08];
    Target_14138C2B0* pTarget;              // 0x08
};

extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

// With the flag set, marks the target active and passes the key on; otherwise sends event 0x12 when the target was
// active (clearing it) or 0x11 when it was not.
// 0x000000014138C2B0
void sub_000000014138C2B0(Owner_14138C2B0* pThis, const bool* pFlag, const unsigned short* pKey)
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
        pThis->pTarget->tListener.OnEvent(0x500000012ull, g_00000001415F6C40);
        return;
    }
    pThis->pTarget->tListener.OnEvent(0x500000011ull, g_00000001415F6C40);
}
