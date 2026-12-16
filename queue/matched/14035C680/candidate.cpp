struct StringRange_14035C680
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_14035C680
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_14035C680* pData);
};
extern char g_0000000141A04A30[];   // 0x0000000141A04A30

struct Target_14035EB80
{
    int nId;
};

struct Record_14035C680
{
    char aData[0x22];
};

void sub_000000014035FA10(Target_14035EB80* pTarget);   // 0x000000014035FA10

// Sends a copy of the 0x22-byte record for the target to the event sink.
// 0x000000014035C680
void sub_000000014035C680(Target_14035EB80* pTarget, const Record_14035C680* pRecord)
{
    if (!pTarget)
        return;
    Record_14035C680 tCopy = *pRecord;
    sub_000000014035FA10(pTarget);
    StringRange_14035C680 tRange = { tCopy.aData, tCopy.aData + sizeof(tCopy.aData) };
    reinterpret_cast<IEventSink_14035C680*>(g_0000000141A04A30)->Send(pTarget->nId, &tRange);
}
