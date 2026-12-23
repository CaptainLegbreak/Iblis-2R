struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

extern void* g_00000001417FB418[];   // 0x00000001417FB418
// The unknown fields, kept as a string with a 16-byte inline buffer (top bit of the capacity: inline).
struct LiteString_14136CD20
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_14136CD20()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    ~LiteString_14136CD20()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
// A generated protobuf (2.x) lite message with no fields, 0x38 bytes.
struct Message_14136CD20
{
    const void* pVtbl;                      // 0x00
    LiteString_14136CD20 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34

    Message_14136CD20() : pVtbl((const char*)g_00000001417FB418)
    {
        nCachedSize = 0;
        aHasBits[0] = 0;
    }
    ~Message_14136CD20() { pVtbl = (const char*)g_00000001417FB418; }
};
struct Reply_14136CD20
{
    virtual void Slot0();
    virtual void Send(void** ppResult, Message_14136CD20* pMessage);
};
struct ReplyRef_14136CD20
{
    union
    {
        unsigned long long nTagged;
        unsigned char nTag;
    };

    Reply_14136CD20* Get() const
    {
        if (nTag & 1)
            return reinterpret_cast<Reply_14136CD20*>(nTagged & ~1ull);
        return reinterpret_cast<Reply_14136CD20*>(const_cast<ReplyRef_14136CD20*>(this));
    }
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
unsigned long long* sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0

struct Target_14136CD20
{
    virtual void Destroy(int nFlags);
    virtual void Call();
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_14136CD20
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;          // 0x00
    };
    char aStorage[0x20];                    // 0x08

    Target_14136CD20* Get() const
    {
        return bHeap ? reinterpret_cast<Target_14136CD20*>(nValue & ~1ull) : reinterpret_cast<Target_14136CD20*>(const_cast<Callback_14136CD20*>(this));
    }
    void Reset()
    {
        if (Target_14136CD20* p = Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    void Call() const { Get()->Call(); }
    ~Callback_14136CD20() { Reset(); }
    Callback_14136CD20& operator=(Callback_14136CD20&& t)
    {
        Reset();
        sub_000000014008F8C0(&nValue, &t.nValue);
        return *this;
    }
};
struct EmptyCallback_14136CD20 : Callback_14136CD20
{
    EmptyCallback_14136CD20() : Callback_14136CD20() { nValue = 1; }
};
struct D2Message1413FF0E0Strc;
void* sub_00000001413FF0E0(D2Message1413FF0E0Strc* pObject);   // 0x00000001413FF0E0
struct Message_00000001413FF520
{
    void MergeFrom(const Message_00000001413FF520& tFrom);   // 0x00000001413FF520
};
struct State_14136CD20
{
    unsigned long long a08[8];              // 0x08

    State_14136CD20();   // 0x00000001413FF0E0
    ~State_14136CD20();   // 0x00000001413FF140
    virtual void Slot0();
    virtual void Slot1();   // 0x00000001413FF720
    virtual void Slot2();   // 0x00000001413FF200
    virtual void Clear();   // 0x00000001413CB220
    void CopyFrom(const State_14136CD20& t)
    {
        if (&t == this)
            return;
        Clear();
        reinterpret_cast<Message_00000001413FF520*>(this)->MergeFrom(reinterpret_cast<const Message_00000001413FF520&>(t));
    }
};
struct State2_14136CD20 : State_14136CD20
{
    void Slot0() override;   // 0x000000014136CAD0
};
struct Listener_14136CD20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Stopped();
};
struct Text_14136CD20
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    void clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};
struct Service_14136CD20
{
    char unk0x00[0x30];
    Listener_14136CD20 tListener;          // 0x30
    char unk0x38[0x60 - 0x38];
    State_14136CD20 tState;                // 0x60
    Text_14136CD20 tName;                  // 0xA8
    char unk0xB8[0xD0 - 0xB8];
    Callback_14136CD20 tOnStop;            // 0xD0
};

// Answers with an empty message, clears the state and calls whoever waits for the stop, once.
// 0x000000014136CD20
void sub_000000014136CD20(Service_14136CD20* pService, const void* pRequest, const ReplyRef_14136CD20& tReply)
{
    {
        Message_14136CD20 tMessage;
        void* pResult = nullptr;
        tReply.Get()->Send(&pResult, &tMessage);
    }
    pService->tState.CopyFrom(State2_14136CD20());
    pService->tListener.Stopped();
    pService->tName.clear();
    if (pService->tOnStop.Get())
        pService->tOnStop.Call();
    pService->tOnStop = EmptyCallback_14136CD20();
}
