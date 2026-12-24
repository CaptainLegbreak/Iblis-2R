struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

extern void* g_000000014170DFC0[];   // 0x000000014170DFC0
// The unknown fields, kept as a string with a 16-byte inline buffer (top bit of the capacity: inline).
struct LiteString_1412DE300
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aBuffer[16];

    LiteString_1412DE300()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000full;
        *pData = 0;
    }
    ~LiteString_1412DE300()
    {
        if ((long long)nCapacity >= 0)
        {
            char* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
// A generated protobuf (2.x) lite message with no fields, 0x38 bytes.
struct Message_1412DE300
{
    const void* pVtbl;                      // 0x00
    LiteString_1412DE300 tUnknownFields;   // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34

    Message_1412DE300() : pVtbl((const char*)g_000000014170DFC0)
    {
        nCachedSize = 0;
        aHasBits[0] = 0;
    }
    ~Message_1412DE300() { pVtbl = (const char*)g_000000014170DFC0; }
};
struct Reply_1412DE300
{
    virtual void Slot0();
    virtual void Send(void** ppResult, Message_1412DE300* pMessage);
};
struct ReplyRef_1412DE300
{
    union
    {
        unsigned long long nTagged;
        unsigned char nTag;
    };

    Reply_1412DE300* Get() const
    {
        if (nTag & 1)
            return reinterpret_cast<Reply_1412DE300*>(nTagged & ~1ull);
        return reinterpret_cast<Reply_1412DE300*>(const_cast<ReplyRef_1412DE300*>(this));
    }
};
union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
unsigned long long* sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80

struct Target_1412DE300
{
    virtual void Destroy(int nFlags);
    virtual void Call();
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412DE300
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nValue;          // 0x00
    };
    char aStorage[0x20];                    // 0x08

    Target_1412DE300* Get() const
    {
        return bHeap ? reinterpret_cast<Target_1412DE300*>(nValue & ~1ull) : reinterpret_cast<Target_1412DE300*>(const_cast<Callback_1412DE300*>(this));
    }
    void Reset()
    {
        if (Target_1412DE300* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
    void Call() const { Get()->Call(); }
    ~Callback_1412DE300() { Reset(); }
    Callback_1412DE300& operator=(Callback_1412DE300&& t)
    {
        Reset();
        sub_000000014007FF80(&nValue, &t.nValue);
        return *this;
    }
};
struct EmptyCallback_1412DE300 : Callback_1412DE300
{
    EmptyCallback_1412DE300() : Callback_1412DE300() { nValue = 1; }
};
struct D2Message1413FF0E0Strc;
void* sub_00000001413702E0(D2Message1413FF0E0Strc* pObject);   // 0x00000001413702E0
struct Message_0000000141370720
{
    void MergeFrom(const Message_0000000141370720& tFrom);   // 0x0000000141370720
};
struct State_1412DE300
{
    unsigned long long a08[8];              // 0x08

    State_1412DE300();   // 0x00000001413702E0
    ~State_1412DE300();   // 0x0000000141370340
    virtual void Slot0();
    virtual void Slot1();   // 0x0000000141370920
    virtual void Slot2();   // 0x0000000141370400
    virtual void Clear();   // 0x000000014133CDD0
    void CopyFrom(const State_1412DE300& t)
    {
        if (&t == this)
            return;
        Clear();
        reinterpret_cast<Message_0000000141370720*>(this)->MergeFrom(reinterpret_cast<const Message_0000000141370720&>(t));
    }
};
struct State2_1412DE300 : State_1412DE300
{
    void Slot0() override;   // 0x00000001412DE0B0
};
struct Listener_1412DE300
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Stopped();
};
struct Text_1412DE300
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    void clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};
struct Service_1412DE300
{
    char unk0x00[0x30];
    Listener_1412DE300 tListener;          // 0x30
    char unk0x38[0x68 - 0x38];
    State_1412DE300 tState;                // 0x68
    Text_1412DE300 tName;                  // 0xB0
    char unk0xB8[0xD8 - 0xC0];
    Callback_1412DE300 tOnStop;            // 0xD8
};

// Answers with an empty message, clears the state and calls whoever waits for the stop, once.
// 0x00000001412DE300
void sub_00000001412DE300(Service_1412DE300* pService, const void* pRequest, const ReplyRef_1412DE300& tReply)
{
    {
        Message_1412DE300 tMessage;
        void* pResult = nullptr;
        tReply.Get()->Send(&pResult, &tMessage);
    }
    pService->tState.CopyFrom(State2_1412DE300());
    pService->tListener.Stopped();
    pService->tName.clear();
    if (pService->tOnStop.Get())
        pService->tOnStop.Call();
    pService->tOnStop = EmptyCallback_1412DE300();
}
