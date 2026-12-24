struct StringRange_140311430
{
    const char* pBegin;
    const char* pEnd;
};

struct IEventSink_140311430
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Send(int nTarget, StringRange_140311430* pData);
};
extern char g_0000000141915830[];   // 0x0000000141915830

struct Target_140313930
{
    int nId;
};

struct Record_140311430
{
    char aData[0x22];
};

void sub_00000001403147B0(Target_140313930* pTarget);   // 0x00000001403147B0

// Sends a copy of the 0x22-byte record for the target to the event sink.
// 0x0000000140311430
void sub_0000000140311430(Target_140313930* pTarget, const Record_140311430* pRecord)
{
    if (!pTarget)
        return;
    Record_140311430 tCopy = *pRecord;
    sub_00000001403147B0(pTarget);
    StringRange_140311430 tRange = { tCopy.aData, tCopy.aData + sizeof(tCopy.aData) };
    reinterpret_cast<IEventSink_140311430*>(g_0000000141915830)->Send(pTarget->nId, &tRange);
}
