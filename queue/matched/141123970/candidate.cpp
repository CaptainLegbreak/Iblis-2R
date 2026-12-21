// Sends the two notifications (ids 0xC20832AFC0000001 and ...02) to the target behind channel nChannel, then
// clears the pending flag and destroys the 0x58-byte entries in place, leaving the array empty.

struct Key_141123970
{
    unsigned long long nValue;
};

struct Target_141123970;
void sub_000000014114DC20(Target_141123970* pTarget, const Key_141123970* pKey);   // 0x000000014114DC20

struct Channel_141123970
{
    virtual Target_141123970* GetTarget();
};

struct Reply_14123A930;
struct Service_14123A930
{
    virtual void Slot0(); virtual void Slot1();
    virtual Channel_141123970* GetChannel(int nChannel);              // slot 2
    virtual void Slot3(); virtual void Slot4();
    virtual void Request(int nFirst, int nSecond, int nKind, void* pData, Reply_14123A930* pReply);   // slot 5
};
struct EventSinkHolder
{
    Service_14123A930* pSink;
};
extern EventSinkHolder g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct Entry_141123970
{
    virtual ~Entry_141123970();
    char aData[0x50];
};

struct EntryArray_141123970
{
    Entry_141123970* pData;             // 0x00
    unsigned long long nCount;          // 0x08

    void Clear()
    {
        Entry_141123970* pEnd = pData + nCount;
        for (Entry_141123970* p = pData; p != pEnd; ++p)
            p->~Entry_141123970();
        nCount = 0;
    }
};

struct Owner_141123970
{
    char unk00[0x70];
    bool bPending;                      // 0x70
    EntryArray_141123970 tEntries;      // 0x78

    void Notify(int nChannel, unsigned long long nId)
    {
        if (Channel_141123970* pChannel = g_0000000141EBC5B8.pSink->GetChannel(nChannel))
        {
            if (Target_141123970* pTarget = pChannel->GetTarget())
            {
                Key_141123970 tKey;
                tKey.nValue = nId;
                sub_000000014114DC20(pTarget, &tKey);
            }
        }
    }

    void Reset(int nChannel);
};

// 0x0000000141123970
void Owner_141123970::Reset(int nChannel)
{
    Notify(nChannel, 0xC20832AFC0000001ull);
    Notify(nChannel, 0xC20832AFC0000002ull);
    bPending = false;
    tEntries.Clear();
}
