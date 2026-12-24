// iblis: std:c++17

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

// A string: inline buffer, the top bit of its capacity says the storage is not owned.
struct String_141304FC0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_141304FC0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDB0((String_1400357E0*)this, pText, nLength);
    }
    String_141304FC0& operator=(String_141304FC0&& tOther);
    ~String_141304FC0()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

// Text keys and values.
struct Map_141304FC0
{
    char pad00[0x20];
};
unsigned long long sub_0000000140084690(Map_141304FC0* pThis, const String_141304FC0& tKey);   // 0x0000000140084690
// iblis: differs the string is passed as the 16-byte view it starts with, straight from its own storage

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
inline String_141304FC0& String_141304FC0::operator=(String_141304FC0&& tOther)
{
    ((String_14007A040*)this)->MoveFrom((String_14007A040&)tOther);
    return *this;
}
struct Map_140B89240;
struct String_140C2E2D0;
struct String_140B89240;
String_140B89240* sub_0000000140B89240(Map_140B89240* pMap, const String_140C2E2D0* pKey);   // 0x0000000140B89240
inline String_141304FC0& GetValue(Map_141304FC0* pMap, const String_141304FC0& tKey)
{
    return *(String_141304FC0*)sub_0000000140B89240((Map_140B89240*)pMap, (const String_140C2E2D0*)&tKey);
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

struct Target_141304FC0
{
    virtual void Destroy(bool bFree) = 0;
};

extern void* g_000000014162D4B0[];   // 0x000000014162D4B0

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_141304FC0
{
    unsigned long long aWords[4];

    explicit Function_141304FC0(const void* pVtbl) { aWords[0] = (unsigned long long)pVtbl; }
    ~Function_141304FC0()
    {
        Target_141304FC0* pTarget = (aWords[0] & 1) ? (Target_141304FC0*)(aWords[0] & ~1ull) : (Target_141304FC0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

struct ILock_141304FC0
{
    virtual void Slot0();
    virtual void Lock(int nFlags);          // 0x08
    virtual void Unlock();                  // 0x10
};

struct Guard_141304FC0
{
    ILock_141304FC0* pLock;
    Guard_141304FC0(ILock_141304FC0* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_141304FC0() { pLock->Unlock(); }
};

struct ISink_141304FC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void OnError(unsigned long long nError, const char* szMessage);   // 0x10  nError: code in the low half, category in the high half
};

struct Attributes_141304FC0
{
    char pad00[0x58];
};

struct IService_141304FC0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void SetAttributes(void* pChannel, void* pOwner, Attributes_141304FC0* pAttributes, const Function_141304FC0& tOnDone);   // 0x18
};

struct Info_141304FC0;
struct Request_141304FC0
{
    void* pVtbl;                            // 0x00
    void* pOwner;                           // 0x08
    ILock_141304FC0* pLock;                 // 0x10
    IService_141304FC0* pService;           // 0x18
    char pad20[0x50];
    ISink_141304FC0 tSink;                  // 0x70
    char pad78[0x30];
    Attributes_141304FC0 tAttributes;       // 0xA8
    Map_141304FC0 tValues;                  // 0x100
    bool bReady;                            // 0x120
    void* pChannel;                         // 0x128

    void Set(const Info_141304FC0* pInfo);
};

struct Info_141304FC0;
String_141304FC0 sub_00000001413037A0(const Info_141304FC0* pInfo);   // 0x00000001413037A0

// Under the lock: when not ready, reports error 12 (category 5) to the sink; otherwise removes the "game_info" value, puts
// the lobby's in "lobby_info" and sends the attributes on.
// 0x0000000141304FC0
void Request_141304FC0::Set(const Info_141304FC0* pInfo)
{
    Guard_141304FC0 tGuard(pLock);
    if (!bReady)
    {
        tSink.OnError(0x50000000Cull, "[INTERNAL] Not connected");
        return;
    }
    sub_0000000140084690(&tValues, String_141304FC0("game_info", sizeof("game_info") - 1));
    GetValue(&tValues, String_141304FC0("lobby_info", sizeof("lobby_info") - 1)) = sub_00000001413037A0(pInfo);
    {
        Function_141304FC0 tOnDone((const char*)g_000000014162D4B0);
        pService->SetAttributes(pChannel, pOwner, &tAttributes, tOnDone);
    }
}
