struct Target_1410743A0;
// Argument 3 is unused (LTCG drops its setup); what the caller passed there is not known.
void sub_00000001410C9270(Target_1410743A0* pTarget, unsigned long long nId, void* pUnused, void* pData);   // 0x00000001410C9270

struct Channel_1410743A0
{
    virtual Target_1410743A0* GetTarget();
};

struct Reply_1411B60C0;
struct Service_1411B60C0
{
    virtual void Slot0(); virtual void Slot1();
    virtual Channel_1410743A0* GetChannel(int nChannel);              // slot 2
    virtual void Slot3(); virtual void Slot4();
    virtual void Request(int nFirst, int nSecond, int nKind, void* pData, Reply_1411B60C0* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_1411B60C0* pSink;
};
extern EventSinkHolder g_0000000141DCD1E8;   // 0x0000000141DCD1E8

inline void Notify_141081D20(int nChannel, unsigned long long nId)
{
    if (Channel_1410743A0* pChannel = g_0000000141DCD1E8.pSink->GetChannel(nChannel))
    {
        if (Target_1410743A0* pTarget = pChannel->GetTarget())
            sub_00000001410C9270(pTarget, nId, pTarget, nullptr);
    }
}

struct Owner_141081D20
{
    void sub_0000000141081D20(int nChannel);
};

// Sends the fifteen notifications of this group (eleven of one family, four of another) to the target behind channel nChannel.
// 0x0000000141081D20
void Owner_141081D20::sub_0000000141081D20(int nChannel)
{
    Notify_141081D20(nChannel, 0x1AE5268680000003ull);
    Notify_141081D20(nChannel, 0x1AE5268680000004ull);
    Notify_141081D20(nChannel, 0x1AE5268680000005ull);
    Notify_141081D20(nChannel, 0x1AE5268680000006ull);
    Notify_141081D20(nChannel, 0x1AE526868000000Aull);
    Notify_141081D20(nChannel, 0x1AE526868000000Bull);
    Notify_141081D20(nChannel, 0x1AE5268680000010ull);
    Notify_141081D20(nChannel, 0x1AE5268680000011ull);
    Notify_141081D20(nChannel, 0x1AE5268680000012ull);
    Notify_141081D20(nChannel, 0x1AE5268680000013ull);
    Notify_141081D20(nChannel, 0x1AE5268680000014ull);
    Notify_141081D20(nChannel, 0x018007BE80000001ull);
    Notify_141081D20(nChannel, 0x018007BE80000002ull);
    Notify_141081D20(nChannel, 0x018007BE80000003ull);
    Notify_141081D20(nChannel, 0x018007BE80000004ull);
}
