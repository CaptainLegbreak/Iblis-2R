#include <new>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Lock_141387370
{
    virtual void Slot0();
    virtual void Enter(int n);
    virtual void Leave();
};
struct Guard_141387370
{
    Lock_141387370* p;

    Guard_141387370(Lock_141387370* pLock) : p(pLock) { p->Enter(0); }
    ~Guard_141387370() { p->Leave(); }
};

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the local buffer
    char aBuffer[16];                       // 0x18

    String_140035890() { nSize = 0; pData = aBuffer; nCapacity = 0x800000000000000F; pData[0] = 0; }
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    String_140035890(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    String_140035890(const String_140035890& t) { sub_000000014005CDA0(this, t.pData, t.nSize); }
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
struct Handler_141387370
{
    virtual void Destroy(int nFlags);
};
struct Payload_1413832F0
{
    unsigned long long nTag;                // 0x00
    char aStorage[32];                      // 0x08

    Payload_1413832F0(decltype(nullptr)) { nTag = 1; }
    ~Payload_1413832F0()
    {
        Handler_141387370* p = (*(const unsigned char*)&nTag & 1) ? (Handler_141387370*)(nTag & ~1ULL) : (Handler_141387370*)this;
        if (p)
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};
struct Object_1413B5280;
struct Object_1413B3440;
void sub_0000000141425A20(Object_1413B5280* pThis, Payload_1413832F0& tHandler);   // 0x0000000141425A20
void sub_00000001413B3440(Object_1413B3440* pThis);   // 0x00000001413B3440
struct ProtoString_1413B9650;
struct Object_14151BF90;
void sub_000000014136DF90(Object_14151BF90* pThis, const char* pValue);   // 0x000000014136DF90
struct Message_140C32A00;
void sub_0000000140C32A00(Message_140C32A00* pThis, const ProtoString_1413B9650* pValue);   // 0x0000000140C32A00
struct Message_141426780;
void sub_0000000141426780(Message_141426780* pMessage);   // 0x0000000141426780
struct MessageBase_141387370
{
    const void* pVtbl;                      // 0x00
    char a08[0x48];                         // 0x08

    MessageBase_141387370();   // 0x0000000141426720
};
extern char g_0000000141800ED8[];   // 0x0000000141800ED8
struct Message_141387370 : MessageBase_141387370
{
    Message_141387370() { pVtbl = g_0000000141800ED8; }
    ~Message_141387370() { sub_0000000141426780(reinterpret_cast<Message_141426780*>(this)); }
};
struct Slot_141387370
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08
};
struct EmptySlot_141387370 : Slot_141387370
{
    __forceinline EmptySlot_141387370() : Slot_141387370() { nValue = 1; }
};
struct Inline_141387370
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18
    __forceinline Inline_141387370()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        aBuffer[0] = 0;
    }
};
struct Shared_141387370
{
    void* pObject;
    void* pShared;
    __forceinline Shared_141387370() : pObject(nullptr), pShared(nullptr) {}
};
// A request: its number, its type's id and its callbacks.
struct Request_141387370
{
    int nState;                             // 0x00
    int nId;                                // 0x04
    unsigned int nTypeId;                   // 0x08
    void* pTarget;                          // 0x10
    EmptySlot_141387370 tCallback18;       // 0x18
    EmptySlot_141387370 tCallback40;       // 0x40
    Inline_141387370 tString68;             // 0x68
    Inline_141387370 tString90;             // 0x90
    EmptySlot_141387370 tCallbackB8;       // 0xB8
    Shared_141387370 tOwner;               // 0xE0

    __forceinline Request_141387370(int n, void* p) : nState(0), nId(n), nTypeId(0xA7C3387C), pTarget(p) {}
    __forceinline ~Request_141387370() { sub_00000001413B3440(reinterpret_cast<Object_1413B3440*>(this)); }
};
struct Channel_141387370
{
    virtual void Slot0();
    virtual void Send(Request_141387370* pRequest);
};
struct Client_141387370
{
    int nId;                                // 0x00
    Channel_141387370* pChannel;           // 0x08

    void Send(void* pTarget, const String_140035890& tName)
    {
        Payload_1413832F0 tHandler(nullptr);
        Request_141387370 tRequest(nId, pTarget);
        sub_0000000141425A20(reinterpret_cast<Object_1413B5280*>(&tRequest), tHandler);
        reinterpret_cast<String_140035890*>(&tRequest.tString68)->assign(tName.pData, tName.nSize);
        pChannel->Send(&tRequest);
    }
};
struct Sink_141387370
{
    virtual void Slot0();
    virtual void OnError(unsigned long long nError, const char* szText);
};
struct Account_141387370
{
    char unk0x00[0x20];
    char tName[0x28];                       // 0x20
};
struct Service_141387370
{
    char unk0x00[0x28];
    Client_141387370 tClient;              // 0x28
    char unk0x38[8];
    Lock_141387370* pLock;                 // 0x40
    char unk0x48[8];
    Account_141387370* pAccount;           // 0x50
    Sink_141387370 tSink;                  // 0x58
    char unk0x60[0x28];
    bool bReady;                            // 0x88
};

// Sends the account's name with a text to the server; an error when the service isn't ready.
// 0x0000000141387370
void sub_0000000141387370(Service_141387370* pService, const char* szText)
{
    Guard_141387370 tGuard(pService->pLock);
    if (!pService->bReady)
    {
        pService->tSink.OnError(0x50000000Dull, "");
        return;
    }
    Message_141387370 tMessage;
    sub_000000014136DF90(reinterpret_cast<Object_14151BF90*>(&tMessage), szText);
    sub_0000000140C32A00(reinterpret_cast<Message_140C32A00*>(&tMessage), reinterpret_cast<const ProtoString_1413B9650*>(pService->pAccount->tName));
    pService->tClient.Send(&tMessage, String_140035890("", 0));
}
