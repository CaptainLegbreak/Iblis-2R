// Sends the two notifications (ids 0xB5DD8A75C0000001 and ...02) to the target behind channel nChannel, then
// clears the pending flag and destroys the 0x38-byte entries in place, leaving the array empty.

struct Key_1410F8740
{
    unsigned long long nValue;
};

struct Target_1410F8740;
void sub_000000014114DC20(Target_1410F8740* pTarget, const Key_1410F8740* pKey);   // 0x000000014114DC20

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

struct Entry_1410F8740
{
    virtual ~Entry_1410F8740();
    char aData[0x30];
};

struct EntryArray_1410F8740
{
    Entry_1410F8740* pData;             // 0x00
    unsigned long long nCount;          // 0x08

    void Clear()
    {
        Entry_1410F8740* pEnd = pData + nCount;
        for (Entry_1410F8740* p = pData; p != pEnd; ++p)
            p->~Entry_1410F8740();
        nCount = 0;
    }
};

struct Owner_1410F8740
{
    char unk00[0x70];
    bool bPending;                      // 0x70
    EntryArray_1410F8740 tEntries;      // 0x78

    void Notify(int nChannel, unsigned long long nId)
    {
        if (Channel_1410F8740* pChannel = g_0000000141EBC5B8.pSink->GetChannel(nChannel))
        {
            if (Target_1410F8740* pTarget = pChannel->GetTarget())
            {
                Key_1410F8740 tKey;
                tKey.nValue = nId;
                sub_000000014114DC20(pTarget, &tKey);
            }
        }
    }

    void Reset(int nChannel);
};

// 0x00000001410F8740
void Owner_1410F8740::Reset(int nChannel)
{
    Notify(nChannel, 0xB5DD8A75C0000001ull);
    Notify(nChannel, 0xB5DD8A75C0000002ull);
    bPending = false;
    tEntries.Clear();
}
