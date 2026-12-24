// Sends the two notifications (ids 0xB5DD8A75C0000001 and ...02) to the target behind channel nChannel, then
// clears the pending flag and destroys the 0x38-byte entries in place, leaving the array empty.

struct Key_1410743A0
{
    unsigned long long nValue;
};

struct Target_1410743A0;
void sub_00000001410C95E0(Target_1410743A0* pTarget, const Key_1410743A0* pKey);   // 0x00000001410C95E0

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

struct Entry_1410743A0
{
    virtual ~Entry_1410743A0();
    char aData[0x30];
};

struct EntryArray_1410743A0
{
    Entry_1410743A0* pData;             // 0x00
    unsigned long long nCount;          // 0x08

    void Clear()
    {
        Entry_1410743A0* pEnd = pData + nCount;
        for (Entry_1410743A0* p = pData; p != pEnd; ++p)
            p->~Entry_1410743A0();
        nCount = 0;
    }
};

struct Owner_1410743A0
{
    char unk00[0x70];
    bool bPending;                      // 0x70
    EntryArray_1410743A0 tEntries;      // 0x78

    void Notify(int nChannel, unsigned long long nId)
    {
        if (Channel_1410743A0* pChannel = g_0000000141DCD1E8.pSink->GetChannel(nChannel))
        {
            if (Target_1410743A0* pTarget = pChannel->GetTarget())
            {
                Key_1410743A0 tKey;
                tKey.nValue = nId;
                sub_00000001410C95E0(pTarget, &tKey);
            }
        }
    }

    void Reset(int nChannel);
};

// 0x00000001410743A0
void Owner_1410743A0::Reset(int nChannel)
{
    Notify(nChannel, 0xB5DD8A75C0000001ull);
    Notify(nChannel, 0xB5DD8A75C0000002ull);
    bPending = false;
    tEntries.Clear();
}
