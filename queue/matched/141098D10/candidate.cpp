struct Storage_14006E5A0;
Storage_14006E5A0* sub_000000014006E5A0(Storage_14006E5A0* pTo, Storage_14006E5A0* pFrom);   // 0x000000014006E5A0

// The type-erased target of a callable.
struct Handler_141098D10
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(int&& nValue);      // 0x08
};

// A callable (std::function-like): the target inline, or a heap pointer with the low bit set.
struct Function_141098D10
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08

    Function_141098D10(const Function_141098D10& tOther)
    {
        nTag = 1;
        sub_000000014006E5A0((Storage_14006E5A0*)this, (Storage_14006E5A0*)&tOther);
    }
    ~Function_141098D10();

    void operator()(int nValue)
    {
        Handler_141098D10* p = (*(const unsigned char*)&nTag & 1) ? (Handler_141098D10*)(nTag & ~1ULL) : (Handler_141098D10*)this;
        p->Invoke(static_cast<int&&>(nValue));
    }
};

// The same requester object, as each of the three senders' units declares it.
struct Requester_14108F8F0
{
    void Send(Function_141098D10 tReply, unsigned long long nValue);   // 0x000000014108F8F0
    // iblis: differs the reply callable is one type here; each sender's unit names its own copy of it
};
struct Requester_14108FAC0
{
    void Send(Function_141098D10 tReply, void* pValue);   // 0x000000014108FAC0
    // iblis: differs the reply callable is one type here; each sender's unit names its own copy of it
};
struct Requester_14108FC70
{
    void Send(Function_141098D10 tReply, void* pValue);   // 0x000000014108FC70
    // iblis: differs the reply callable is one type here; each sender's unit names its own copy of it
};
struct Requester_141098D10;

struct Query_141098D10
{
    char pad00[0x08];
    Requester_141098D10* pRequester;        // 0x08
    char pad10[0x28 - 0x10];
    Function_141098D10 tReply;              // 0x28

    void sub_0000000141098D10(const int* pResult);
};

// With a result, passes it to the reply; without one, sends the three requests, each with a copy of the reply.
// 0x0000000141098D10
void Query_141098D10::sub_0000000141098D10(const int* pResult)
{
    Requester_141098D10* p = pRequester;
    if (*pResult)
    {
        tReply(*pResult);
        return;
    }
    reinterpret_cast<Requester_14108F8F0*>(p)->Send(tReply, 0);
    reinterpret_cast<Requester_14108FAC0*>(p)->Send(tReply, nullptr);
    reinterpret_cast<Requester_14108FC70*>(p)->Send(tReply, nullptr);
}
