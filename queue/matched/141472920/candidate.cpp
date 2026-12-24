// Handles a message: builds its name (0x141471560) and hands it with the message's id (+0x28) and payload (+0x78)
// to the owner's handler 0x141472170; when that refuses it, passes the owner's source's current state (slot 1) to
// the owner's sink (slot 4).
struct String_14007A040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Message_141472920
{
    char pad00[0x28];
    int nId;                                // 0x28
    char pad2C[0x78 - 0x2C];
    unsigned char aPayload[8];              // 0x78
};
struct State_141472920
{
    void* p;
    State_141472920(const State_141472920& tOther);
};
class Source_141472920
{
public:
    virtual void Slot0();
    virtual State_141472920 GetState();
};
struct Sink_141472920;
struct SinkVtbl_141472920
{
    void* aSlots[4];
    void (*pfnReport)(Sink_141472920* pSink, const State_141472920* pState);   // 0x20
};
struct Sink_141472920
{
    const SinkVtbl_141472920* pVtbl;
};
struct Owner_141472920
{
    char pad00[0x20];
    Source_141472920* pSource;              // 0x20
    char pad28[0x50 - 0x28];
    Sink_141472920* pSink;                  // 0x50
};
String_14007A040* sub_0000000141471560(String_14007A040* pName, Message_141472920* pMessage);   // 0x0000000141471560
bool sub_0000000141472170(Owner_141472920* pOwner, int nId, String_14007A040* pName, unsigned char* pPayload);   // 0x0000000141472170

struct Handler_141472920
{
    void* pVtbl;                            // 0x00
    Owner_141472920* pOwner;                // 0x08

    void Handle(Message_141472920* pMessage);
};

// 0x0000000141472920
void Handler_141472920::Handle(Message_141472920* pMessage)
{
    Owner_141472920* pOwner = this->pOwner;
    bool bOk;
    {
        String_14007A040 tName;
        String_14007A040* pName = sub_0000000141471560(&tName, pMessage);
        bOk = sub_0000000141472170(pOwner, pMessage->nId, pName, pMessage->aPayload);
        if (!tName.bLocal)
        {
            char* pData = tName.pData;
            sub_0000000140B3AC60()->Free(pData);
        }
    }
    if (!bOk)
    {
        Sink_141472920* pSink = pOwner->pSink;
        void (*pfnReport)(Sink_141472920*, const State_141472920*) = pSink->pVtbl->pfnReport;
        State_141472920 tState = pOwner->pSource->GetState();
        pfnReport(pSink, &tState);
    }
}
