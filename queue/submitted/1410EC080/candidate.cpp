union Tagged14005F1C0 { unsigned char bHeap : 1; unsigned long long nValue; };
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
void sub_000000014008F8C0(unsigned long long* pTo, const unsigned long long* pFrom);   // 0x000000014008F8C0
// iblis: differs it returns pTo, which no caller here uses
void sub_0000000140A7CCF0(void* pMember);   // 0x0000000140A7CCF0

extern void* g_00000001417CAB10[];   // 0x00000001417CAB10

// A sub-message the reply owns; its slot 0 is the deleting destructor.
struct SubMessage_1410EC080
{
    virtual ~SubMessage_1410EC080();
};

// The reply message handed to the callback (vtable 0x1417CAB10).
struct Message_1410EC080
{
    const void* pVtbl;                      // 0x00
    void* pMetadata;                        // 0x08
    unsigned int _has_bits_[1];             // 0x10
    int _cached_size_;                      // 0x14
    SubMessage_1410EC080* first_;           // 0x18
    SubMessage_1410EC080* second_;          // 0x20

    static Message_1410EC080* default_instance_;   // 0x0000000141E0F938

    Message_1410EC080() : pVtbl(g_00000001417CAB10), pMetadata(0), _has_bits_(), _cached_size_(0), first_(0), second_(0) {}
    ~Message_1410EC080()
    {
        pVtbl = g_00000001417CAB10;
        if (this != default_instance_)
        {
            delete first_;
            delete second_;
        }
        sub_0000000140A7CCF0(&pMetadata);
    }
};

struct Request_1410EC080;

// The callable's interface: slot 1 runs it.
struct ICallback_1410EC080
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(const Request_1410EC080* pRequest, Message_1410EC080* pReply);
};

// A callable: inline in the slot, or on the heap with bit 0 of the first word set.
struct Callback_1410EC080
{
    unsigned long long nValue;
    char aStorage[32];

    Callback_1410EC080() { nValue = 1; }
    Callback_1410EC080(Callback_1410EC080&& other)
    {
        nValue = 1;
        sub_000000014008F8C0(&nValue, &other.nValue);
    }
    ~Callback_1410EC080() { Clear(); }
    ICallback_1410EC080* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (ICallback_1410EC080*)(nValue & ~1ull) : (ICallback_1410EC080*)this;
    }
    void Clear()
    {
        ICallback_1410EC080* pObject = Get();
        if (pObject)
        {
            pObject->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct Request_1410EC080
{
    int nStatus;
};

struct Owner_1410EC080
{
    char aPad[0x120];
    Callback_1410EC080 tOnReply;            // 0x120
};

// Takes the pending reply callback out of its slot and runs it with an empty reply.
// 0x00000001410EC080
void sub_00000001410EC080(Owner_1410EC080* self, const Request_1410EC080* pRequest)
{
    if (pRequest->nStatus == 0)
        return;
    Callback_1410EC080& tSlot = self->tOnReply;
    if (!tSlot.Get())
        return;
    Callback_1410EC080 tCallback(static_cast<Callback_1410EC080&&>(tSlot));
    tSlot.Clear();
    Message_1410EC080 tReply;
    tCallback.Get()->Invoke(pRequest, &tReply);
}
