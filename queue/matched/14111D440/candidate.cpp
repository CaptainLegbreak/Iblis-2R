struct Storage_1400781C0;
Storage_1400781C0* sub_00000001400781C0(Storage_1400781C0* pTo, Storage_1400781C0* pFrom);   // 0x00000001400781C0

// The type-erased target of a callable.
struct Handler_14111D440
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(int&& nValue);      // 0x08
};

// A callable (std::function-like): the target inline, or a heap pointer with the low bit set.
struct Function_14111D440
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08

    Function_14111D440(const Function_14111D440& tOther)
    {
        nTag = 1;
        sub_00000001400781C0((Storage_1400781C0*)this, (Storage_1400781C0*)&tOther);
    }
    ~Function_14111D440();

    void operator()(int nValue)
    {
        Handler_14111D440* p = (*(const unsigned char*)&nTag & 1) ? (Handler_14111D440*)(nTag & ~1ULL) : (Handler_14111D440*)this;
        p->Invoke(static_cast<int&&>(nValue));
    }
};

// The same requester object, as each of the three senders' units declares it.
struct Requester_141113D20
{
    void Send(Function_14111D440 tReply, unsigned long long nValue);   // 0x0000000141113D20
    // iblis: differs the reply callable is one type here; each sender's unit names its own copy of it
};
struct Requester_141113EF0
{
    void Send(Function_14111D440 tReply, void* pValue);   // 0x0000000141113EF0
    // iblis: differs the reply callable is one type here; each sender's unit names its own copy of it
};
struct Requester_1411140A0
{
    void Send(Function_14111D440 tReply, void* pValue);   // 0x00000001411140A0
    // iblis: differs the reply callable is one type here; each sender's unit names its own copy of it
};
struct Requester_14111D440;

struct Query_14111D440
{
    char pad00[0x08];
    Requester_14111D440* pRequester;        // 0x08
    char pad10[0x28 - 0x10];
    Function_14111D440 tReply;              // 0x28

    void sub_000000014111D440(const int* pResult);
};

// With a result, passes it to the reply; without one, sends the three requests, each with a copy of the reply.
// 0x000000014111D440
void Query_14111D440::sub_000000014111D440(const int* pResult)
{
    Requester_14111D440* p = pRequester;
    if (*pResult)
    {
        tReply(*pResult);
        return;
    }
    reinterpret_cast<Requester_141113D20*>(p)->Send(tReply, 0);
    reinterpret_cast<Requester_141113EF0*>(p)->Send(tReply, nullptr);
    reinterpret_cast<Requester_1411140A0*>(p)->Send(tReply, nullptr);
}
