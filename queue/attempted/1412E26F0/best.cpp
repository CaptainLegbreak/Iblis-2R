// iblis: std:c++17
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

union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_1412E26F0
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412E26F0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTagged;         // 0x00
    };
    char aStorage[0x20];                    // 0x08

    Target_1412E26F0* Get()
    {
        return bHeap ? reinterpret_cast<Target_1412E26F0*>(nTagged & ~1ull) : reinterpret_cast<Target_1412E26F0*>(this);
    }
    ~Callback_1412E26F0()
    {
        if (Target_1412E26F0* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct LobbyV1Impl;
struct Impl_1412E26F0
{
    LobbyV1Impl* pLobby;                    // 0x00
};
struct ImplBase_1412E26F0
{
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Call();   // 0x00000001412E3A20
    virtual void* MoveTo(void* pTo);   // 0x000000014005F0C0
    virtual void* CopyTo(void* pTo);   // 0x00000001412E39E0
};
struct Functor_1412E26F0 : ImplBase_1412E26F0, Impl_1412E26F0
{
    Functor_1412E26F0(const Impl_1412E26F0& t) : Impl_1412E26F0(t) {}
};
struct Handler_1412E26F0 : Callback_1412E26F0
{
    Handler_1412E26F0(const Impl_1412E26F0& t) { ::new ((void*)&nTagged) Functor_1412E26F0(t); }
};

extern "C" unsigned long long strlen(const char* szText);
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
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}
// Blizzard's string with its 16-byte inline buffer.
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
        nCapacity = 0x800000000000000Full;
        *pData = 0;
    }
    static void* operator new(unsigned long long nSize) noexcept { return GetAllocator()->Allocate(nSize, 0x10); }
    void* assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    void assign(const char* szText)
    {
        unsigned long long nLength = 0;
        if (*szText)
            nLength = strlen(szText);
        assign(szText, nLength);
    }
};
struct ProtoString_14132B2C0;
// the shared empty string
extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30
inline String_1400357E0* GetEmptyStringAlreadyInited() { return reinterpret_cast<String_1400357E0*>(g_0000000141CFBD30); }

struct String_1400357E0;
namespace google { namespace protobuf { namespace internal {
const String_1400357E0& GetEmptyString();   // 0x00000001406A3620
} } }
extern const char g_000000014171ED70[];   // 0x000000014171ED70
struct SendChatMessage_1412E26F0
{
    const void* pVtbl;                      // 0x00
    String_1400357E0 tUnknownFields;        // 0x08
    union
    {
        unsigned long long nBitsAndSize;    // 0x30  cleared in one go
        struct
        {
            unsigned int aHasBits[1];       // 0x30
            int nCachedSize;                // 0x34
        };
    };
    unsigned long long nLobbyId;            // 0x38
    String_1400357E0* pText;                // 0x40

    SendChatMessage_1412E26F0() : pVtbl(g_000000014171ED70)
    {
        ::google::protobuf::internal::GetEmptyString();
        pText = GetEmptyStringAlreadyInited();
        nBitsAndSize = 0;
        nLobbyId = 0;
    }
    ~SendChatMessage_1412E26F0();   // 0x000000014137EAD0
    void set_lobby_id(unsigned long long n)
    {
        aHasBits[0] |= 1;
        nLobbyId = n;
    }
    void set_text(const char* szText)
    {
        aHasBits[0] |= 2;
        if (pText == GetEmptyStringAlreadyInited())
            pText = new String_1400357E0;
        pText->assign(szText);
    }
};

struct ILock_1412E26F0
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};
struct Guard_1412E26F0
{
    ILock_1412E26F0* pLock;

    Guard_1412E26F0(ILock_1412E26F0* p) : pLock(p) { pLock->Lock(false); }
    ~Guard_1412E26F0() { pLock->Unlock(); }
};
struct Lobby_1412E26F0
{
    char unk0x00[0x14];
    bool bOwner;                            // 0x14
};
struct Node_1412E26F0
{
    Node_1412E26F0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Lobby_1412E26F0* pLobby;                // 0x10
};
struct Iterator_1412E26F0
{
    Node_1412E26F0* pNode;                  // 0x00
    Node_1412E26F0** ppBucket;              // 0x08
    Node_1412E26F0** ppEnd;                 // 0x10
};
struct Map_1412E26F0
{
    unsigned long long aUnknown[5];

    Iterator_1412E26F0 find(unsigned long long nKey);   // 0x00000001412E2A20
    Node_1412E26F0* Lookup(unsigned long long nKey)
    {
        const Iterator_1412E26F0 tFound = find(nKey);
        return tFound.pNode;
    }
};
struct Client_1412E26F0
{
    void* pVtbl;                            // 0x00
    void* aUnknown[3];

    void SendChatMessage(SendChatMessage_1412E26F0* pRequest, Callback_1412E26F0& tHandler);   // 0x0000000141372FD0
};
struct LobbyV1Impl
{
    void* pVtbl;                            // 0x00
    Client_1412E26F0 tClient;               // 0x08
    ILock_1412E26F0* pLock;                 // 0x28
    char unk0x30[0x40];
    bool bConnected;                        // 0x70
    Map_1412E26F0 tLobbies;                 // 0x78

    void SendChatMessage(unsigned long long nLobbyId, const char* szText);
};

// 0x00000001412E26F0
void LobbyV1Impl::SendChatMessage(unsigned long long nLobbyId, const char* szText)
{
    Guard_1412E26F0 tGuard(pLock);
    if (!szText)
        return;
    if (!bConnected)
        return;
    if (!tLobbies.Lookup(nLobbyId))
        return;
    SendChatMessage_1412E26F0 tRequest;
    tRequest.set_lobby_id(nLobbyId);
    tRequest.set_text(szText);
    tClient.SendChatMessage(&tRequest, Handler_1412E26F0(Impl_1412E26F0{this}));
}
