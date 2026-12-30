// iblis: std:c++17
#include <new>
extern "C" unsigned long long strlen(const char* szText);
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
struct IAllocator_415AEB00
{
    virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
__forceinline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
// Blizzard's string with its 16-byte inline buffer.
struct NoText {};
struct Bits { unsigned long long n : 63; unsigned long long b : 1; };
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10  top bit: pData is the inline buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        reinterpret_cast<Bits&>(nCapacity).n = 15; reinterpret_cast<Bits&>(nCapacity).b = 1;
        *pData = 0;
    }
    String_1400357E0(NoText) {}
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    void* assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    void assign(const char* szText)
    {
        unsigned long long nLength;
        if (*szText)
            nLength = strlen(szText);
        else
            nLength = 0;
        assign(szText, nLength);
    }
};
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
inline String_1400357E0* GetEmptyStringAlreadyInited() { return reinterpret_cast<String_1400357E0*>(g_0000000141CFBD30); }
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
__forceinline String_1400357E0* CreateString()
{
    void* const p = GetAllocator()->Allocate(sizeof(String_1400357E0), 0x10);
    if (!p)
        return nullptr;
    return ::new (p) String_1400357E0;
}
// A text a function gave back.
struct Text : String_1400357E0
{
    Text(const Text& t);
    explicit Text(NoText) : String_1400357E0(NoText()) {}
    ~Text()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};
struct Bytes_1412EA120
{
    unsigned char* pData;                   // 0x00
    unsigned long long nSize;               // 0x08
    char a10[0x18];
};
String_1400357E0* sub_00000001412EA120(String_1400357E0* pText, const Bytes_1412EA120* pBytes);   // 0x00000001412EA120
extern const char g_0000000141724B68[];   // 0x0000000141724B68
struct Object_1413A3410
{
    const void* pVtbl;                      // 0x00
    String_1400357E0 tUnknownFields;        // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    String_1400357E0* pName;                // 0x38
    String_1400357E0* pLocal;               // 0x40
    String_1400357E0* pRemote;              // 0x48
    String_1400357E0* pToken;               // 0x50
    int nTime;                              // 0x58
    int nIndex;                             // 0x5c

    Object_1413A3410() : pVtbl(g_0000000141724B68)
    {
        GetEmptyString();
        nCachedSize = 0;
        pName = GetEmptyStringAlreadyInited();
        pLocal = GetEmptyStringAlreadyInited();
        pRemote = GetEmptyStringAlreadyInited();
        pToken = GetEmptyStringAlreadyInited();
        nTime = 0;
        nIndex = 0;
        memset(aHasBits, 0, sizeof(aHasBits));
    }
    ~Object_1413A3410();   // 0x00000001413A3470
    __forceinline void set_name(const char* szText)
    {
        aHasBits[0] |= 1;
        if (pName == GetEmptyStringAlreadyInited())
            pName = CreateString();
        pName->assign(szText);
    }
    __forceinline static void Set(String_1400357E0*& pField, const String_1400357E0& t)
    {
        if (pField == GetEmptyStringAlreadyInited())
            pField = CreateString();
        if (pField != &t)
            pField->assign(t.pData, t.nSize);
    }
    __forceinline void set_local(const String_1400357E0& t) { aHasBits[0] |= 2; Set(pLocal, t); }
    __forceinline void set_remote(const String_1400357E0& t) { aHasBits[0] |= 4; Set(pRemote, t); }
    __forceinline void set_token(const String_1400357E0& t) { aHasBits[0] |= 8; Set(pToken, t); }
    __forceinline void set_time(int n) { aHasBits[0] |= 0x10; nTime = n; }
    __forceinline void set_index(int n) { aHasBits[0] |= 0x20; nIndex = n; }
};
// A host and port: kind 2, the host text, the address and the port.
struct Address_1412BF6B0
{
    int nKind;                              // 0x00
    char a04[0x34];

    Text sub_00000001412BF6B0() const;   // 0x00000001412BF6B0
};
// One connection that was tried.
struct Element_1412F4300
{
    Address_1412BF6B0 tLocal;               // 0x00
    Address_1412BF6B0 tRemote;              // 0x38
    Bytes_1412EA120 tToken;                 // 0x70
    int nTime;                              // 0x98
};
void sub_00000001412F4300(Element_1412F4300* pFirst, Element_1412F4300* pLast);   // 0x00000001412F4300
struct Attempts
{
    Element_1412F4300* pData;               // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    __forceinline Element_1412F4300* begin() const { return pData; }
    __forceinline Element_1412F4300* end() const { return pData + nSize; }
    __forceinline void clear() { sub_00000001412F4300(pData, pData + nSize); nSize = 0; }
};
struct IMessages
{
    virtual void Slot0(); virtual void Slot1();
    virtual void Send(const Object_1413A3410& t);
};
struct ILock
{
    virtual void Slot0();
    virtual void Lock(int n);
    virtual void Unlock();
};
struct Guard
{
    ILock* const pLock;

    Guard(ILock* p) : pLock(p) { pLock->Lock(0); }
    ~Guard() { pLock->Unlock(); }
};
struct GameMaster
{
    char a000[0x20];
    ILock* pLock;                           // 0x020
    char a028[0x58 - 0x28];
    IMessages* pMessages;                   // 0x058
    char a060[0x3c8 - 0x60];
    Attempts tAttempts;                     // 0x3c8
    bool bAttempts;                         // 0x3e0

    void sub_00000001412F23B0(const char* szName);
};

// Sends off what is known of the connections that were tried, and forgets them.
// 0x00000001412F23B0
void GameMaster::sub_00000001412F23B0(const char* szName)
{
    Guard tGuard(pLock);
    int nIndex = 0;
    for (const Element_1412F4300& t : tAttempts)
    {
        Object_1413A3410 tMessage;
        // non-original: an empty loop (no code is left of it); its reads of the message settle which of the message and the text comes first on the stack
        for (int nOnce = 1; nOnce < 2; ++nOnce)
        {
            if (tMessage.pName == tMessage.pLocal | tMessage.pRemote == tMessage.pToken) {}
        }
        tMessage.set_name(szName ? szName : "");
        tMessage.set_token(*sub_00000001412EA120(&const_cast<Text&>(static_cast<const Text&>(Text(NoText()))), &t.tToken));
        tMessage.set_time(t.nTime);
        tMessage.set_index(++nIndex);
        if (t.tLocal.nKind == 2)
        {
            const Text tText = t.tLocal.sub_00000001412BF6B0();
            tMessage.set_local(tText);
        }
        if (t.tRemote.nKind == 2)
        {
            const Text tText = t.tRemote.sub_00000001412BF6B0();
            tMessage.set_remote(tText);
        }
        pMessages->Send(tMessage);
    }
    bAttempts = false;
    tAttempts.clear();
}
