// A callable slot: 1 alone is empty.
struct Payload_1412F4B00
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08
};
struct EmptyPayload_141326950 : Payload_1412F4B00
{
    __forceinline EmptyPayload_141326950() : Payload_1412F4B00() { nValue = 1; }
};

// Blizzard's string, empty in its inline buffer.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18
    __forceinline String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        aBuffer[0] = 0;
    }
};

struct Object_14136B1E0;
struct ITarget_141326950
{
    virtual void Slot0();
    virtual void Send(Object_14136B1E0* pRequest);
};
struct Object_1413250D0;
struct Object_141326F00;

struct Shared_141326950
{
    void* pObject;
    void* pShared;
    __forceinline Shared_141326950() : pObject(nullptr), pShared(nullptr) {}
};

// A request: its number, its type's id and its callbacks.
struct Request_141326950
{
    int nState;                             // 0x00
    int nId;                                // 0x04
    unsigned int nTypeId;                   // 0x08
    void* pTarget;                          // 0x10
    EmptyPayload_141326950 tCallback18;     // 0x18
    EmptyPayload_141326950 tCallback40;     // 0x40
    String_1400357E0 tString68;             // 0x68
    String_1400357E0 tString90;             // 0x90
    EmptyPayload_141326950 tCallbackB8;     // 0xB8
    Shared_141326950 tOwner;                // 0xE0

    __forceinline Request_141326950(int n, void* p) : nState(0), nId(n), nTypeId(0x4414B87D), pTarget(p) {}
};

void sub_0000000141396C00(Object_141326F00* pThis, Payload_1412F4B00& tHandler);   // 0x0000000141396C00
void sub_00000001413250D0(Object_1413250D0* pThis);   // 0x00000001413250D0

struct Text_1413966B0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void sub_00000001400648B0(String_1400357E0* pString, const char* pText, unsigned long long nSize);   // 0x00000001400648B0
// iblis: differs this unit's own view of the types; same registers and sizes

struct Client_141326950
{
    int nId;                                // 0x00
    ITarget_141326950* pChannel;            // 0x08

    void sub_00000001413966B0(void* pTarget, Payload_1412F4B00& tHandler, const Text_1413966B0* pText);
};

// Sends a request about pTarget whose answer goes to tHandler.
// 0x00000001413966B0
void Client_141326950::sub_00000001413966B0(void* pTarget, Payload_1412F4B00& tHandler, const Text_1413966B0* pText)
{
    Request_141326950 tRequest(nId, pTarget);
    sub_0000000141396C00((Object_141326F00*)&tRequest, tHandler);
    sub_00000001400648B0(&tRequest.tString68, pText->pData, pText->nSize);
    pChannel->Send((Object_14136B1E0*)&tRequest);
    sub_00000001413250D0((Object_1413250D0*)&tRequest);
}
