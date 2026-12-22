// Handles a message: builds its name (0x1414FFBA0) and hands it with the message's id (+0x28) and payload (+0x78)
// to the owner's handler 0x1415007B0; when that refuses it, passes the owner's source's current state (slot 1) to
// the owner's sink (slot 4), otherwise tells the sink so (slot 5). Once the sink is done, that is reported once.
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
struct State_141500E50
{
    void* p;
    State_141500E50(const State_141500E50& tOther);
};
class Source_141500E50
{
public:
    virtual void Slot0();
    virtual State_141500E50 GetState();
};
struct Sink_141500E50;
struct SinkVtbl_141500E50
{
    void* aSlots00[2];                                                           // 0x00
    bool (*pfnIsDone)(Sink_141500E50* pSink);                                    // 0x10
    void* pSlot18;                                                               // 0x18
    void (*pfnReport)(Sink_141500E50* pSink, const State_141500E50* pState);   // 0x20
    void (*pfnAccept)(Sink_141500E50* pSink);                                  // 0x28
};
struct Sink_141500E50
{
    const SinkVtbl_141500E50* pVtbl;
};
struct Owner_141500F60
{
    char pad00[0x20];
    Source_141500E50* pSource;              // 0x20
    char pad28[0x50 - 0x28];
    Sink_141500E50* pSink;                  // 0x50
    char pad58[0x100 - 0x58];
    bool bReported;                         // 0x100
};
String_140088E90* sub_00000001414FFBA0(String_140088E90* pName, Message_141500F60* pMessage);   // 0x00000001414FFBA0
bool sub_00000001415007B0(Owner_141500F60* pOwner, int nId, String_140088E90* pName, unsigned char* pPayload);   // 0x00000001415007B0

struct ISink_141500E50
{
    virtual void Slot0();
    virtual void Slot1();
    virtual bool IsDone();
    virtual void Slot3();
    virtual void Report(const State_141500E50& tState);
    virtual void Accept();
};
inline void Report_141500E50(Sink_141500E50* pSink, Source_141500E50* pSource)
{
    void (*pfnReport)(Sink_141500E50*, const State_141500E50*) = pSink->pVtbl->pfnReport;
    State_141500E50 tState = pSource->GetState();
    pfnReport(pSink, &tState);
}
struct Handler_141500E50
{
    void* pVtbl;                            // 0x00
    Owner_141500F60* pOwner;                // 0x08

    void Handle(Message_141500F60* pMessage);
};

int sub_00000001414DDBA0();   // 0x00000001414DDBA0

// 0x0000000141500E50
void Handler_141500E50::Handle(Message_141500F60* pMessage)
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
    Sink_141500E50* pSink = pOwner->pSink;
    if (bOk)
        pSink->pVtbl->pfnAccept(pSink);
    else
    {
        Report_141500E50(pSink, pOwner->pSource);
    }
    if (pOwner->pSink->pVtbl->pfnIsDone(pOwner->pSink) && !pOwner->bReported)
    {
        if (sub_00000001414DDBA0())
            sub_00000001414DDBA0();
        pOwner->bReported = true;
    }
}
