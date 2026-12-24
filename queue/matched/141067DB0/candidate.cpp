union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
void sub_000000014007FF80(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014007FF80
// iblis: differs it returns pTo, which no caller here uses
void sub_0000000140A02FE0(void* pMember);   // 0x0000000140A02FE0

extern void* g_00000001416DD5B8[];   // 0x00000001416DD5B8

// A sub-message the reply owns; its slot 0 is the deleting destructor.
struct SubMessage_141067DB0
{
    virtual ~SubMessage_141067DB0();
};

// The reply message handed to the callback (vtable 0x1416DD5B8).
struct Message_141067DB0
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    SubMessage_141067DB0* first_;           // 0x18
    SubMessage_141067DB0* second_;          // 0x20

    static Message_141067DB0* default_instance_;   // 0x0000000141D20718

    Message_141067DB0() : pVtbl(g_00000001416DD5B8), pMetadata(0), _has_bits_(), _cached_size_(0), first_(0), second_(0) {}
    ~Message_141067DB0()
    {
        pVtbl = g_00000001416DD5B8;
        if (this != default_instance_)
        {
            delete first_;
            delete second_;
        }
        sub_0000000140A02FE0(&pMetadata);
    }
};

struct Request_141067DB0;

// The callable's interface: slot 1 runs it.
struct ICallback_141067DB0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const Request_141067DB0* pRequest, Message_141067DB0* pReply);
};

// A callable: inline in the slot, or on the heap with bit 0 of the first word set.
struct Callback_141067DB0
{
    unsigned long long nValue;
    char aStorage[32];

    Callback_141067DB0() { nValue = 1; }
    Callback_141067DB0(Callback_141067DB0&& other)
    {
        nValue = 1;
        sub_000000014007FF80(&nValue, &other.nValue);
    }
    ~Callback_141067DB0() { Clear(); }
    ICallback_141067DB0* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (ICallback_141067DB0*)(nValue & ~1ull) : (ICallback_141067DB0*)this;
    }
    void Clear()
    {
        ICallback_141067DB0* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct Request_141067DB0
{
    int nStatus;
};

struct Owner_141067DB0
{
    char aPad[0x120];
    Callback_141067DB0 tOnReply;            // 0x120
};

// Takes the pending reply callback out of its slot and runs it with an empty reply.
// 0x0000000141067DB0
void sub_0000000141067DB0(Owner_141067DB0* self, const Request_141067DB0* pRequest)
{
    if (pRequest->nStatus == 0)
        return;
    Callback_141067DB0& tSlot = self->tOnReply;
    if (!tSlot.Get())
        return;
    Callback_141067DB0 tCallback(static_cast<Callback_141067DB0&&>(tSlot));
    tSlot.Clear();
    Message_141067DB0 tReply;
    tCallback.Get()->Invoke(pRequest, &tReply);
}
