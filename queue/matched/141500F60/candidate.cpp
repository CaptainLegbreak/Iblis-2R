// Handles a message: builds its name (0x1414FFBA0) and hands it with the message's id (+0x28) and payload (+0x78)
// to the owner's handler 0x1415007B0; when that refuses it, passes the owner's source's current state (slot 1) to
// the owner's sink (slot 4).
struct String_140088E90
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Message_141500F60
{
    char pad00[0x28];
    int nId;                                // 0x28
    char pad2C[0x78 - 0x2C];
    unsigned char aPayload[8];              // 0x78
};
struct State_141500F60
{
    void* p;
    State_141500F60(const State_141500F60& tOther);
};
class Source_141500F60
{
public:
    virtual void Slot0();
    virtual State_141500F60 GetState();
};
struct Sink_141500F60;
struct SinkVtbl_141500F60
{
    void* aSlots[4];
    void (*pfnReport)(Sink_141500F60* pSink, const State_141500F60* pState);   // 0x20
};
struct Sink_141500F60
{
    const SinkVtbl_141500F60* pVtbl;
};
struct Owner_141500F60
{
    char pad00[0x20];
    Source_141500F60* pSource;              // 0x20
    char pad28[0x50 - 0x28];
    Sink_141500F60* pSink;                  // 0x50
};
String_140088E90* sub_00000001414FFBA0(String_140088E90* pName, Message_141500F60* pMessage);   // 0x00000001414FFBA0
bool sub_00000001415007B0(Owner_141500F60* pOwner, int nId, String_140088E90* pName, unsigned char* pPayload);   // 0x00000001415007B0

struct Handler_141500F60
{
    void* pVtbl;                            // 0x00
    Owner_141500F60* pOwner;                // 0x08

    void Handle(Message_141500F60* pMessage);
};

// 0x0000000141500F60
void Handler_141500F60::Handle(Message_141500F60* pMessage)
{
    Owner_141500F60* pOwner = this->pOwner;
    bool bOk;
    {
        String_140088E90 tName;
        String_140088E90* pName = sub_00000001414FFBA0(&tName, pMessage);
        bOk = sub_00000001415007B0(pOwner, pMessage->nId, pName, pMessage->aPayload);
        if (!tName.bLocal)
        {
            char* pData = tName.pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
    if (!bOk)
    {
        Sink_141500F60* pSink = pOwner->pSink;
        void (*pfnReport)(Sink_141500F60*, const State_141500F60*) = pSink->pVtbl->pfnReport;
        State_141500F60 tState = pOwner->pSource->GetState();
        pfnReport(pSink, &tState);
    }
}
