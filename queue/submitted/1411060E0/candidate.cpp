struct Target_1410F8740;
// Argument 3 is unused (LTCG drops its setup); what the caller passed there is not known.
void sub_000000014114D8B0(Target_1410F8740* pTarget, unsigned long long nId, void* pUnused, void* pData);   // 0x000000014114D8B0

struct Channel_1410F8740
{
    virtual Target_1410F8740* GetTarget();
};

struct Reply_14123A930;
struct Service_14123A930
{
    virtual void Slot0(); virtual void Slot1();
    virtual Channel_1410F8740* GetChannel(int nChannel);              // slot 2
    virtual void Slot3(); virtual void Slot4();
    virtual void Request(int nFirst, int nSecond, int nKind, void* pData, Reply_14123A930* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_14123A930* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

inline void Notify_1411060E0(int nChannel, unsigned long long nId)
{
    if (Channel_1410F8740* pChannel = g_0000000141EBC5B8.pSink->GetChannel(nChannel))
    {
        if (Target_1410F8740* pTarget = pChannel->GetTarget())
            sub_000000014114D8B0(pTarget, nId, pTarget, nullptr);
    }
}

struct Owner_1411060E0
{
    void sub_00000001411060E0(int nChannel);
};

// Sends the fifteen notifications of this group (eleven of one family, four of another) to the target behind channel nChannel.
// 0x00000001411060E0
void Owner_1411060E0::sub_00000001411060E0(int nChannel)
{
    Notify_1411060E0(nChannel, 0x1AE5268680000003ull);
    Notify_1411060E0(nChannel, 0x1AE5268680000004ull);
    Notify_1411060E0(nChannel, 0x1AE5268680000005ull);
    Notify_1411060E0(nChannel, 0x1AE5268680000006ull);
    Notify_1411060E0(nChannel, 0x1AE526868000000Aull);
    Notify_1411060E0(nChannel, 0x1AE526868000000Bull);
    Notify_1411060E0(nChannel, 0x1AE5268680000010ull);
    Notify_1411060E0(nChannel, 0x1AE5268680000011ull);
    Notify_1411060E0(nChannel, 0x1AE5268680000012ull);
    Notify_1411060E0(nChannel, 0x1AE5268680000013ull);
    Notify_1411060E0(nChannel, 0x1AE5268680000014ull);
    Notify_1411060E0(nChannel, 0x018007BE80000001ull);
    Notify_1411060E0(nChannel, 0x018007BE80000002ull);
    Notify_1411060E0(nChannel, 0x018007BE80000003ull);
    Notify_1411060E0(nChannel, 0x018007BE80000004ull);
}
