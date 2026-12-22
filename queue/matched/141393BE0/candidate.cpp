// iblis: std:c++17
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// A string: inline buffer, the top bit of its capacity says the storage is not owned.
struct String_141393BE0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_141393BE0(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0((String_140035890*)this, pText, nLength);
    }
    ~String_141393BE0()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// Text keys and values.
struct Map_141393BE0
{
    char pad00[0x20];
};
unsigned long long sub_0000000140095230(Map_141393BE0* pThis, const String_141393BE0& tKey);   // 0x0000000140095230
// iblis: differs the string is passed as the 16-byte view it starts with, straight from its own storage

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Target_141393BE0
{
    virtual void Destroy(bool bFree) = 0;
};

extern const char g_00000001417193F0[];   // 0x00000001417193F0

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_141393BE0
{
    unsigned long long aWords[4];

    explicit Function_141393BE0(const void* pVtbl) { aWords[0] = (unsigned long long)pVtbl; }
    ~Function_141393BE0()
    {
        Target_141393BE0* pTarget = (aWords[0] & 1) ? (Target_141393BE0*)(aWords[0] & ~1ull) : (Target_141393BE0*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct ILock_141393BE0
{
    virtual void Slot0();
    virtual void Lock(int nFlags);          // 0x08
    virtual void Unlock();                  // 0x10
};

struct Guard_141393BE0
{
    ILock_141393BE0* pLock;
    Guard_141393BE0(ILock_141393BE0* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_141393BE0() { pLock->Unlock(); }
};

struct ISink_141393BE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void OnError(unsigned long long nError, const char* szMessage);   // 0x10  nError: code in the low half, category in the high half
};

struct Attributes_141393BE0
{
    char pad00[0x58];
};

struct IService_141393BE0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void SetAttributes(void* pChannel, void* pOwner, Attributes_141393BE0* pAttributes, const Function_141393BE0& tOnDone);   // 0x18
};

struct Request_141393BE0
{
    void* pVtbl;                            // 0x00
    void* pOwner;                           // 0x08
    ILock_141393BE0* pLock;                 // 0x10
    IService_141393BE0* pService;           // 0x18
    char pad20[0x50];
    ISink_141393BE0 tSink;                  // 0x70
    char pad78[0x28];
    Attributes_141393BE0 tAttributes;       // 0xA0
    Map_141393BE0 tValues;                  // 0xF8
    bool bReady;                            // 0x118
    void* pChannel;                         // 0x120

    void Clear();
};

// Under the lock: when not ready, reports error 12 (category 5) to the sink; otherwise removes the "lobby_info" value and
// sends the attributes on.
// 0x0000000141393BE0
void Request_141393BE0::Clear()
{
    Guard_141393BE0 tGuard(pLock);
    if (!bReady)
    {
        tSink.OnError(0x50000000Cull, g_00000001415F6C40);
        return;
    }
    sub_0000000140095230(&tValues, String_141393BE0("lobby_info", sizeof("lobby_info") - 1));
    {
        Function_141393BE0 tOnDone(g_00000001417193F0);
        pService->SetAttributes(pChannel, pOwner, &tAttributes, tOnDone);
    }
}
