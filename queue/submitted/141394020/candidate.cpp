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
struct String_141394020
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x10];                     // 0x18

    String_141394020(const char* pText, unsigned long long nLength)
    {
        sub_000000014005CDA0((String_140035890*)this, pText, nLength);
    }
    String_141394020& operator=(String_141394020&& tOther);
    ~String_141394020()
    {
        if (!bNotOwned)
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

// Text keys and values.
struct Map_141394020
{
    char pad00[0x20];
};
unsigned long long sub_0000000140095230(Map_141394020* pThis, const String_141394020& tKey);   // 0x0000000140095230
// iblis: differs the string is passed as the 16-byte view it starts with, straight from its own storage

struct String_140088E90
{
    void MoveFrom(String_140088E90& tOther);   // 0x0000000140088E90
};
inline String_141394020& String_141394020::operator=(String_141394020&& tOther)
{
    ((String_140088E90*)this)->MoveFrom((String_140088E90&)tOther);
    return *this;
}
struct Map_140C03CC0;
struct String_140CA9E50;
struct String_140C03CC0;
String_140C03CC0* sub_0000000140C03CC0(Map_140C03CC0* pMap, const String_140CA9E50* pKey);   // 0x0000000140C03CC0
inline String_141394020& GetValue(Map_141394020* pMap, const String_141394020& tKey)
{
    return *(String_141394020*)sub_0000000140C03CC0((Map_140C03CC0*)pMap, (const String_140CA9E50*)&tKey);
}

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};
void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0

struct Target_141394020
{
    virtual void Destroy(bool bFree) = 0;
};

extern void* g_00000001417193F0[];   // 0x00000001417193F0

// A small-buffer callable: word 0 is the vtable of an inline target, or a heap pointer tagged with bit 0.
struct Function_141394020
{
    unsigned long long aWords[4];

    explicit Function_141394020(const void* pVtbl) { aWords[0] = (unsigned long long)pVtbl; }
    ~Function_141394020()
    {
        Target_141394020* pTarget = (aWords[0] & 1) ? (Target_141394020*)(aWords[0] & ~1ull) : (Target_141394020*)this;
        if (pTarget)
        {
            pTarget->Destroy(false);
            sub_000000014005F1C0((Tagged14005F1C0*)this);
        }
    }
};

struct ILock_141394020
{
    virtual void Slot0();
    virtual void Lock(int nFlags);          // 0x08
    virtual void Unlock();                  // 0x10
};

struct Guard_141394020
{
    ILock_141394020* pLock;
    Guard_141394020(ILock_141394020* p) : pLock(p) { pLock->Lock(0); }
    ~Guard_141394020() { pLock->Unlock(); }
};

struct ISink_141394020
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void OnError(unsigned long long nError, const char* szMessage);   // 0x10  nError: code in the low half, category in the high half
};

struct Attributes_141394020
{
    char pad00[0x58];
};

struct IService_141394020
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void SetAttributes(void* pChannel, void* pOwner, Attributes_141394020* pAttributes, const Function_141394020& tOnDone);   // 0x18
};

struct Info_141394020;
struct Request_141394020
{
    void* pVtbl;                            // 0x00
    void* pOwner;                           // 0x08
    ILock_141394020* pLock;                 // 0x10
    IService_141394020* pService;           // 0x18
    char pad20[0x50];
    ISink_141394020 tSink;                  // 0x70
    char pad78[0x28];
    Attributes_141394020 tAttributes;       // 0xA0
    Map_141394020 tValues;                  // 0xF8
    bool bReady;                            // 0x118
    void* pChannel;                         // 0x120

    void Set(const Info_141394020* pInfo);
};

struct Info_141394020;
String_141394020 sub_0000000141392A10(const Info_141394020* pInfo);   // 0x0000000141392A10

// Under the lock: when not ready, reports error 12 (category 5) to the sink; otherwise removes the "lobby_info" value, puts
// the game's in "game_info" and sends the attributes on.
// 0x0000000141394020
void Request_141394020::Set(const Info_141394020* pInfo)
{
    Guard_141394020 tGuard(pLock);
    if (!bReady)
    {
        tSink.OnError(0x50000000Cull, "");
        return;
    }
    sub_0000000140095230(&tValues, String_141394020("lobby_info", sizeof("lobby_info") - 1));
    GetValue(&tValues, String_141394020("game_info", sizeof("game_info") - 1)) = sub_0000000141392A10(pInfo);
    {
        Function_141394020 tOnDone((const char*)g_00000001417193F0);
        pService->SetAttributes(pChannel, pOwner, &tAttributes, tOnDone);
    }
}
