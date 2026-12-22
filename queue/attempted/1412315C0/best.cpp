extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

// iblis: std:c++17
// 0x00000001412315C0  asks the service for a reply message about the request and, when it gives one, hands the
// message to the stored callback; the local message is destroyed at the end
struct Owned_14117B200
{
    virtual void* DeletingDestructor(unsigned int nFlags) = 0;
};
struct Owner_17BEC0;
extern const char g_00000001417DB5C8[];   // 0x00000001417DB5C8
extern Owner_17BEC0* g_0000000141E0FDC8;   // 0x0000000141E0FDC8
void sub_0000000140A7CCF0(void* p0);   // 0x0000000140A7CCF0

struct Member08_1412315C0
{
    unsigned long long nFirst;
    ~Member08_1412315C0()
    {
        sub_0000000140A7CCF0((void*)this);
    }
};

struct Message_1412315C0
{
    const void* pVtbl;                  // 0x00
    Member08_1412315C0 tMember08;       // 0x08
    unsigned int _has_bits_[1];         // 0x10
    int _cached_size_;                  // 0x14
    Owned_14117B200* pOwned18;          // 0x18
    Owned_14117B200* pOwned20;          // 0x20
    Owned_14117B200* pOwned28;          // 0x28

    Message_1412315C0()
    {
        pVtbl = g_00000001417DB5C8;
        tMember08.nFirst = 0;
        _cached_size_ = 0;
        memset(_has_bits_, 0, sizeof(_has_bits_));
        pOwned18 = nullptr;
        pOwned20 = nullptr;
        pOwned28 = nullptr;
    }
    ~Message_1412315C0()
    {
        pVtbl = g_00000001417DB5C8;
        if ((void*)this != (void*)g_0000000141E0FDC8)
        {
            if (pOwned18)
                pOwned18->DeletingDestructor(1);
            if (pOwned20)
                pOwned20->DeletingDestructor(1);
            if (pOwned28)
                pOwned28->DeletingDestructor(1);
        }
    }
};

struct Service_1412315C0
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Slot4();
    virtual bool Query(int nA, int nB, int nKind, unsigned long long nKey, Message_1412315C0* pReply);   // 0x28
};
extern Service_1412315C0* g_0000000141EBC5B8;   // 0x0000000141EBC5B8

struct Callback_1412315C0
{
    virtual void Slot0();
    virtual void Invoke(Message_1412315C0* pMessage);
};

struct Request_1412315C0
{
    int nKind;                          // 0x00
    char pad04[0x14];
    unsigned long long nKey;            // 0x18
};

struct Owner_1412315C0
{
    char pad00[8];
    int nA;                             // 0x08
    int nB;                             // 0x0C
    unsigned long long nCallback;       // 0x10  the callback itself, or a pointer to it with the low bit set

    __forceinline Callback_1412315C0* GetCallback()
    {
        Callback_1412315C0* pCallback = reinterpret_cast<Callback_1412315C0*>(&nCallback);
        if (*reinterpret_cast<unsigned char*>(&nCallback) & 1)
            pCallback = reinterpret_cast<Callback_1412315C0*>(nCallback & ~1ull);
        return pCallback;
    }

    void sub_00000001412315C0(const Request_1412315C0* pRequest);
};

// 0x00000001412315C0
void Owner_1412315C0::sub_00000001412315C0(const Request_1412315C0* pRequest)
{
    Service_1412315C0* pService = g_0000000141EBC5B8;
    Message_1412315C0 tReply;
    if (pService->Query(nA, nB, pRequest->nKind, pRequest->nKey, &tReply))
        GetCallback()->Invoke(&tReply);
}
