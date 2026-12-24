extern const char g_000000014170DFC0[];   // 0x000000014170DFC0
extern void* g_00000001417136C8[];   // 0x00000001417136C8

struct IPayload_1412F3230
{
    virtual void Destroy(int nFlags);
};

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70

// A callable slot: bit 0 set means it holds a heap pointer (1 alone is empty); clear means the object lives in the slot.
struct Payload_1412F4B00
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08

    IPayload_1412F3230* Get()
    {
        return (*(unsigned char*)&nValue & 1) ? (IPayload_1412F3230*)(nValue & ~1ull) : (IPayload_1412F3230*)this;
    }
    ~Payload_1412F4B00()
    {
        if (IPayload_1412F3230* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70((Tagged14005F1C0*)this);
        }
    }
};

// Blizzard's string, empty in its inline buffer.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16] = {};                  // 0x18
    __forceinline String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        aBuffer[0] = 0;
    }
};

struct NamedBase_1412F3230
{
    const void* pVtbl;                      // 0x00
    __forceinline NamedBase_1412F3230() { pVtbl = g_000000014170DFC0; }
};

// The request's target: a named object with an empty name.
struct Target_1412F3230 : NamedBase_1412F3230
{
    String_1400357E0 tName;                 // 0x08
    void* pExtra = nullptr;                 // 0x30
};

struct Object_14132F0A0;
void sub_000000014132F0A0(Object_14132F0A0* pObject);   // 0x000000014132F0A0

struct Client_141326950
{
    void sub_000000014137FAA0(void* pTarget, Payload_1412F4B00& tHandler);   // 0x000000014137FAA0
};

struct Owner_1412F3230
{
    char pad00[0x10];
    Client_141326950 tClient;               // 0x10
    char pad11[0x2F9 - 0x11];
    bool bEnabled;                          // 0x2F9
};

// When enabled, sends the client a request whose answer comes back to this owner.
// 0x00000001412F3230
void sub_00000001412F3230(Owner_1412F3230* pOwner)
{
    if (!pOwner->bEnabled)
        return;
    Payload_1412F4B00 tHandler;
    Target_1412F3230 tTarget;
    tHandler.nValue = (unsigned long long)g_00000001417136C8;
    *(Owner_1412F3230**)tHandler.aStorage = pOwner;
    pOwner->tClient.sub_000000014137FAA0(&tTarget, tHandler);
    sub_000000014132F0A0((Object_14132F0A0*)&tTarget);
}
