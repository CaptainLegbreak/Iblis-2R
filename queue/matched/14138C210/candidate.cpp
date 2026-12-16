extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

class Sink_14138C210
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void SetValue(unsigned short nValue);
    virtual void Fail(unsigned long long nStatus, const char* szMessage);   // status: code in the low dword, category 5 in the high
};

struct Target_14138C210
{
    char unk0x000[0x288];
    Sink_14138C210 tSink;                   // 0x288
    char unk0x290[0x28];
    bool bEnabled;                          // 0x2B8
};

struct Owner_14138C210
{
    void* pVtbl;                            // 0x00
    Target_14138C210* pTarget;              // 0x08
};

// Passes the value on when *pEnabled is set; otherwise reports status 0x12 (after disabling) or 0x11 in category 5.
// 0x000000014138C210
void sub_000000014138C210(Owner_14138C210* pOwner, const bool* pEnabled, const unsigned short* pValue)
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
        pOwner->pTarget->tSink.Fail(0x500000012, g_00000001415F6C40);
    }
    else
    {
        pOwner->pTarget->tSink.Fail(0x500000011, g_00000001415F6C40);
    }
}
