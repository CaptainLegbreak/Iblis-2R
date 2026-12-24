#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Lock_1412F86F0
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_1412F86F0
{
    Lock_1412F86F0* p;

    Guard_1412F86F0(Lock_1412F86F0* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_1412F86F0() { p->Leave(); }
};

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    String_1400357E0(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    String_1400357E0(const String_1400357E0& t) { sub_000000014005CDB0(this, t.pData, t.nSize); }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Handler_1412F86F0
{
    virtual void Destroy(int nFlags);
};
struct Payload_1412F4B00
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08

    Payload_1412F4B00(decltype(nullptr)) { nTag = 1; }
    ~Payload_1412F4B00()
    {
        Handler_1412F86F0* p = (*(const unsigned char*)&nTag & 1) ? (Handler_1412F86F0*)(nTag & ~1ULL) : (Handler_1412F86F0*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};
struct Object_141326F00;
struct Object_1413250D0;
void sub_0000000141396C00(Object_141326F00* pThis, Payload_1412F4B00& tHandler);   // 0x0000000141396C00
void sub_00000001413250D0(Object_1413250D0* pThis);   // 0x00000001413250D0
struct ProtoString_14132B2C0;
struct Object_14148D950;
void sub_00000001412D5900(Object_14148D950* pThis, const char* pValue);   // 0x00000001412D5900
struct Message_140BB7A90;
void sub_0000000140BB7A90(Message_140BB7A90* pThis, const ProtoString_14132B2C0* pValue);   // 0x0000000140BB7A90
struct Message_141397950;
void sub_0000000141397950(Message_141397950* pMessage);   // 0x0000000141397950
struct MessageBase_1412F86F0
{
    const void* pVtbl;                      // 0x00
    char a08[0x48];                         // 0x08

    MessageBase_1412F86F0();   // 0x00000001413978F0
};
extern char g_0000000141713DA8[];   // 0x0000000141713DA8
struct Message_1412F86F0 : MessageBase_1412F86F0
{
    Message_1412F86F0() { pVtbl = g_0000000141713DA8; }
    ~Message_1412F86F0() { sub_0000000141397950(reinterpret_cast<Message_141397950*>(this)); }
};
struct Slot_1412F86F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08
};
struct EmptySlot_1412F86F0 : Slot_1412F86F0
{
    __forceinline EmptySlot_1412F86F0() : Slot_1412F86F0() { nValue = 1; }
};
struct Inline_1412F86F0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18
    __forceinline Inline_1412F86F0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        aBuffer[0] = 0;
    }
};
struct Shared_1412F86F0
{
    void* pObject;
    void* pShared;
    __forceinline Shared_1412F86F0() : pObject(nullptr), pShared(nullptr) {}
};
// A request: its number, its type's id and its callbacks.
struct Request_1412F86F0
{
    int nState;                             // 0x00
    int nId;                                // 0x04
    unsigned int nTypeId;                   // 0x08
    void* pTarget;                          // 0x10
    EmptySlot_1412F86F0 tCallback18;       // 0x18
    EmptySlot_1412F86F0 tCallback40;       // 0x40
    Inline_1412F86F0 tString68;             // 0x68
    Inline_1412F86F0 tString90;             // 0x90
    EmptySlot_1412F86F0 tCallbackB8;       // 0xB8
    Shared_1412F86F0 tOwner;               // 0xE0

    __forceinline Request_1412F86F0(int n, void* p) : nState(0), nId(n), nTypeId(0xA7C3387C), pTarget(p) {}
    __forceinline ~Request_1412F86F0() { sub_00000001413250D0(reinterpret_cast<Object_1413250D0*>(this)); }
};
struct Channel_1412F86F0
{
    virtual void Slot0();
    virtual void Send(Request_1412F86F0* pRequest);
};
struct Client_1412F86F0
{
    int nId;                                // 0x00
    Channel_1412F86F0* pChannel;           // 0x08

    void Send(void* pTarget, const String_1400357E0& tName)
    {
        Payload_1412F4B00 tHandler(nullptr);
        Request_1412F86F0 tRequest(nId, pTarget);
        sub_0000000141396C00(reinterpret_cast<Object_141326F00*>(&tRequest), tHandler);
        reinterpret_cast<String_1400357E0*>(&tRequest.tString68)->assign(tName.pData, tName.nSize);
        pChannel->Send(&tRequest);
    }
};
struct Sink_1412F86F0
{
    virtual void Slot0();
    virtual void OnError(unsigned long long nError, const char* szText);
};
struct Account_1412F86F0
{
    char unk0x00[0x20];
    char tName[0x28];                       // 0x20
};
struct Service_1412F86F0
{
    char unk0x00[0x28];
    Client_1412F86F0 tClient;              // 0x28
    char unk0x38[8];
    Lock_1412F86F0* pLock;                 // 0x40
    char unk0x48[8];
    Account_1412F86F0* pAccount;           // 0x50
    Sink_1412F86F0 tSink;                  // 0x58
    char unk0x60[0x30];
    bool bReady;                            // 0x90
};

// Sends the account's name with a text to the server; an error when the service isn't ready.
// 0x00000001412F86F0
void sub_00000001412F86F0(Service_1412F86F0* pService, const char* szText)
{
    Guard_1412F86F0 tGuard(pService->pLock);
    if (!pService->bReady)
    {
        pService->tSink.OnError(0x50000000Dull, "[INTERNAL] Not connected");
        return;
    }
    Message_1412F86F0 tMessage;
    sub_00000001412D5900(reinterpret_cast<Object_14148D950*>(&tMessage), szText);
    sub_0000000140BB7A90(reinterpret_cast<Message_140BB7A90*>(&tMessage), reinterpret_cast<const ProtoString_14132B2C0*>(pService->pAccount->tName));
    pService->tClient.Send(&tMessage, String_1400357E0("", 0));
}
