extern const char g_00000001417FB418[];   // 0x00000001417FB418
extern void* g_00000001417FFFE8[];   // 0x00000001417FFFE8

struct IPayload_141381A80
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

// A callable slot: bit 0 set means it holds a heap pointer (1 alone is empty); clear means the object lives in the slot.
struct Payload_1413832F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    IPayload_141381A80* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_141381A80*)(nValue & ~1ull) : (IPayload_141381A80*)this;
    }
    ~Payload_1413832F0()
    {
        if (IPayload_141381A80* p = Get())
        {
            p->Destroy(0);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

// Blizzard's string, empty in its inline buffer.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16] = {};                  // 0x18
    __forceinline String_140035890()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        aBuffer[0] = 0;
    }
};

struct NamedBase_141381A80
{
    const void* pVtbl;                      // 0x00
    __forceinline NamedBase_141381A80() { pVtbl = g_00000001417FB418; }
};

// The request's target: a named object with an empty name.
struct Target_141381A80 : NamedBase_141381A80
{
    String_140035890 tName;                 // 0x08
    void* pExtra = nullptr;                 // 0x30
};

struct Object_1413BD430;
void sub_00000001413BD430(Object_1413BD430* pObject);   // 0x00000001413BD430

struct Client_1413B4CD0
{
    void sub_000000014140E8C0(void* pTarget, Payload_1413832F0& tHandler);   // 0x000000014140E8C0
};

struct Owner_141381A80
{
    char pad00[0x10];
    Client_1413B4CD0 tClient;               // 0x10
    char pad11[0x2F9 - 0x11];
    bool bEnabled;                          // 0x2F9
};

// When enabled, sends the client a request whose answer comes back to this owner.
// 0x0000000141381A80
void sub_0000000141381A80(Owner_141381A80* pOwner)
{
    if (!pOwner->bEnabled)
        return;
    Payload_1413832F0 tHandler;
    Target_141381A80 tTarget;
    tHandler.nValue = (unsigned long long)g_00000001417FFFE8;
    *(Owner_141381A80**)tHandler.aStorage = pOwner;
    pOwner->tClient.sub_000000014140E8C0(&tTarget, tHandler);
    sub_00000001413BD430((Object_1413BD430*)&tTarget);
}
