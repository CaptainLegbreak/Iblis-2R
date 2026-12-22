// A callable slot: 1 alone is empty.
struct Payload_1413832F0
{
    unsigned long long nValue;              // 0x00
    char aStorage[0x20];                    // 0x08
};
struct EmptyPayload_1413B4CD0 : Payload_1413832F0
{
    __forceinline EmptyPayload_1413B4CD0() : Payload_1413832F0() { nValue = 1; }
};

// Blizzard's string, empty in its inline buffer.
struct String_140035890
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18
    __forceinline String_140035890()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0xF;
        bNotOwned = 1;
        aBuffer[0] = 0;
    }
};

struct Object_1413F9FD0;
struct ITarget_1413B4CD0
{
    virtual void Slot0();
    virtual void Send(Object_1413F9FD0* pRequest);
};
struct Object_1413B3440;
struct Object_1413B5280;

struct Shared_1413B4CD0
{
    void* pObject;
    void* pShared;
    __forceinline Shared_1413B4CD0() : pObject(nullptr), pShared(nullptr) {}
};

// A request: its number, its type's id and its callbacks.
struct Request_1413B4CD0
{
    int nState;                             // 0x00
    int nId;                                // 0x04
    unsigned int nTypeId;                   // 0x08
    void* pTarget;                          // 0x10
    EmptyPayload_1413B4CD0 tCallback18;     // 0x18
    EmptyPayload_1413B4CD0 tCallback40;     // 0x40
    String_140035890 tString68;             // 0x68
    String_140035890 tString90;             // 0x90
    EmptyPayload_1413B4CD0 tCallbackB8;     // 0xB8
    Shared_1413B4CD0 tOwner;                // 0xE0

    __forceinline Request_1413B4CD0(int n, void* p) : nState(0), nId(n), nTypeId(0x4414B87D), pTarget(p) {}
};

void sub_0000000141425A20(Object_1413B5280* pThis, Payload_1413832F0& tHandler);   // 0x0000000141425A20
void sub_00000001413B3440(Object_1413B3440* pThis);   // 0x00000001413B3440

struct Text_1414254D0
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
void sub_0000000140069E00(String_140035890* pString, const char* pText, unsigned long long nSize);   // 0x0000000140069E00
// iblis: differs this unit's own view of the types; same registers and sizes

struct Client_1413B4CD0
{
    int nId;                                // 0x00
    ITarget_1413B4CD0* pChannel;            // 0x08

    void sub_00000001414254D0(void* pTarget, Payload_1413832F0& tHandler, const Text_1414254D0* pText);
};

// Sends a request about pTarget whose answer goes to tHandler.
// 0x00000001414254D0
void Client_1413B4CD0::sub_00000001414254D0(void* pTarget, Payload_1413832F0& tHandler, const Text_1414254D0* pText)
{
    Request_1413B4CD0 tRequest(nId, pTarget);
    sub_0000000141425A20((Object_1413B5280*)&tRequest, tHandler);
    sub_0000000140069E00(&tRequest.tString68, pText->pData, pText->nSize);
    pChannel->Send((Object_1413F9FD0*)&tRequest);
    sub_00000001413B3440((Object_1413B3440*)&tRequest);
}
