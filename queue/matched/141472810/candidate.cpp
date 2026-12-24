// Handles a message: builds its name (0x141471560) and hands it with the message's id (+0x28) and payload (+0x78)
// to the owner's handler 0x141472170; when that refuses it, passes the owner's source's current state (slot 1) to
// the owner's sink (slot 4), otherwise tells the sink so (slot 5). Once the sink is done, that is reported once.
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
struct State_141472810
{
    void* p;
    State_141472810(const State_141472810& tOther);
};
class Source_141472810
{
public:
    virtual void Slot0();
    virtual State_141472810 GetState();
};
struct Sink_141472810;
struct SinkVtbl_141472810
{
    void* aSlots00[2];                                                           // 0x00
    bool (*pfnIsDone)(Sink_141472810* pSink);                                    // 0x10
    void* pSlot18;                                                               // 0x18
    void (*pfnReport)(Sink_141472810* pSink, const State_141472810* pState);   // 0x20
    void (*pfnAccept)(Sink_141472810* pSink);                                  // 0x28
};
struct Sink_141472810
{
    const SinkVtbl_141472810* pVtbl;
};
struct Owner_141472920
{
    char pad00[0x20];
    Source_141472810* pSource;              // 0x20
    char pad28[0x50 - 0x28];
    Sink_141472810* pSink;                  // 0x50
    char pad58[0x100 - 0x58];
    bool bReported;                         // 0x100
};
String_14007A040* sub_0000000141471560(String_14007A040* pName, Message_141472920* pMessage);   // 0x0000000141471560
bool sub_0000000141472170(Owner_141472920* pOwner, int nId, String_14007A040* pName, unsigned char* pPayload);   // 0x0000000141472170

struct ISink_141472810
{
    virtual void Slot0();
    virtual void Slot1();
    virtual bool IsDone();
    virtual void Slot3();
    virtual void Report(const State_141472810& tState);
    virtual void Accept();
};
inline void Report_141472810(Sink_141472810* pSink, Source_141472810* pSource)
{
    void (*pfnReport)(Sink_141472810*, const State_141472810*) = pSink->pVtbl->pfnReport;
    State_141472810 tState = pSource->GetState();
    pfnReport(pSink, &tState);
}
struct Handler_141472810
{
    void* pVtbl;                            // 0x00
    Owner_141472920* pOwner;                // 0x08

    void Handle(Message_141472920* pMessage);
};

int sub_000000014144F570();   // 0x000000014144F570

// 0x0000000141472810
void Handler_141472810::Handle(Message_141472920* pMessage)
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
    Sink_141472810* pSink = pOwner->pSink;
    if (bOk)
        pSink->pVtbl->pfnAccept(pSink);
    else
    {
        Report_141472810(pSink, pOwner->pSource);
    }
    if (pOwner->pSink->pVtbl->pfnIsDone(pOwner->pSink) && !pOwner->bReported)
    {
        if (sub_000000014144F570())
            sub_000000014144F570();
        pOwner->bReported = true;
    }
}
