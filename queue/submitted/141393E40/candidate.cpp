// iblis: std:c++17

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
struct String_141393E40
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_141393E40(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0((String_140035890*)this, pText, nLength);
    }
    String_141393E40& operator=(String_141393E40&& tOther);
    ~String_141393E40()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// Text keys and values.
struct Map_141393E40
{
    char pad00[0x20];
};
unsigned long long sub_0000000140095230(Map_141393E40* pThis, const String_141393E40& tKey);   // 0x0000000140095230
// iblis: differs the string is passed as the 16-byte view it starts with, straight from its own storage

struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
inline String_141393E40& String_141393E40::operator=(String_141393E40&& tOther)
{
    ((String_140088E90*)this)->MoveFrom((String_140088E90&)tOther);
    return *this;
}
struct Map_140C03CC0;
struct String_140CA9E50;
struct String_140C03CC0;
String_140C03CC0* sub_0000000140C03CC0(Map_140C03CC0* pMap, const String_140CA9E50* pKey);   // 0x0000000140C03CC0
inline String_141393E40& GetValue(Map_141393E40* pMap, const String_141393E40& tKey)
{
    return *(String_141393E40*)sub_0000000140C03CC0((Map_140C03CC0*)pMap, (const String_140CA9E50*)&tKey);
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Target_141393E40
{
    virtual void Destroy(bool bFree) = 0;
};

extern void* g_00000001417193F0[];   // 0x00000001417193F0

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_141393E40
{
    unsigned long long aWords[4];

    explicit Function_141393E40(const void* pVtbl) { aWords[0] = (unsigned long long)pVtbl; }
    ~Function_141393E40()
    {
        Target_141393E40* pTarget = (aWords[0] & 1) ? (Target_141393E40*)(aWords[0] & ~1ull) : (Target_141393E40*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct ILock_141393E40
{
    virtual void Slot0();
    virtual void Lock(int nFlags);          // 0x08
    virtual void Unlock();                  // 0x10
};

struct Guard_141393E40
{
    ILock_141393E40* pLock;
    Guard_141393E40(ILock_141393E40* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_141393E40() { pLock->Unlock(); }
};

struct ISink_141393E40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void OnError(unsigned long long nError, const char* szMessage);   // 0x10  nError: code in the low half, category in the high half
};

struct Attributes_141393E40
{
    char pad00[0x58];
};

struct IService_141393E40
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void SetAttributes(void* pChannel, void* pOwner, Attributes_141393E40* pAttributes, const Function_141393E40& tOnDone);   // 0x18
};

struct Info_141393E40;
struct Request_141393E40
{
    void* pVtbl;                            // 0x00
    void* pOwner;                           // 0x08
    ILock_141393E40* pLock;                 // 0x10
    IService_141393E40* pService;           // 0x18
    char pad20[0x50];
    ISink_141393E40 tSink;                  // 0x70
    char pad78[0x28];
    Attributes_141393E40 tAttributes;       // 0xA0
    Map_141393E40 tValues;                  // 0xF8
    bool bReady;                            // 0x118
    void* pChannel;                         // 0x120

    void Set(const Info_141393E40* pInfo);
};

struct Info_141393E40;
String_141393E40 sub_0000000141392640(const Info_141393E40* pInfo);   // 0x0000000141392640

// Under the lock: when not ready, reports error 12 (category 5) to the sink; otherwise removes the "game_info" value, puts
// the lobby's in "lobby_info" and sends the attributes on.
// 0x0000000141393E40
void Request_141393E40::Set(const Info_141393E40* pInfo)
{
    Guard_141393E40 tGuard(pLock);
    if (!bReady)
    {
        tSink.OnError(0x50000000Cull, "");
        return;
    }
    sub_0000000140095230(&tValues, String_141393E40("game_info", sizeof("game_info") - 1));
    GetValue(&tValues, String_141393E40("lobby_info", sizeof("lobby_info") - 1)) = sub_0000000141392640(pInfo);
    {
        Function_141393E40 tOnDone((const char*)g_00000001417193F0);
        pService->SetAttributes(pChannel, pOwner, &tAttributes, tOnDone);
    }
}
