class Sink_1412FD7E0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void SetValue(unsigned short nValue);
    virtual void Fail(unsigned long long nStatus, const char* szMessage);   // status: code in the low dword, category 5 in the high
};

struct Target_1412FD7E0
{
    char unk0x000[0x288];
    Sink_1412FD7E0 tSink;                   // 0x288
    char unk0x290[0x30];
    bool bEnabled;                          // 0x2C0
};

struct Owner_1412FD7E0
{
    void* pVtbl;                            // 0x00
    Target_1412FD7E0* pTarget;              // 0x08
};

// Passes the value on when *pEnabled is set; otherwise reports status 0x12 (after disabling) or 0x11 in category 5.
// 0x00000001412FD7E0
void sub_00000001412FD7E0(Owner_1412FD7E0* pOwner, const bool* pEnabled, const unsigned short* pValue)
{
    unsigned short nValue = *pValue;
    bool bEnabled = *pEnabled;
    if (bEnabled)
    {
        pOwner->pTarget->bEnabled = bEnabled;
        pOwner->pTarget->tSink.SetValue(nValue);
    }
    else if (pOwner->pTarget->bEnabled)
    {
        pOwner->pTarget->bEnabled = false;
        pOwner->pTarget->tSink.Fail(0x500000012, "[INTERNAL] Unbound");
    }
    else
    {
        pOwner->pTarget->tSink.Fail(0x500000011, "[INTERNAL] Failed to bind to local port");
    }
}
