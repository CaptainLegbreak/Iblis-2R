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
struct Target_1412E1DA0
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412E1DA0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTagged;         // 0x00
    };
    char aStorage[0x20];                    // 0x08

    Target_1412E1DA0* Get()
    {
        return bHeap ? reinterpret_cast<Target_1412E1DA0*>(nTagged & ~1ull) : reinterpret_cast<Target_1412E1DA0*>(this);
    }
    ~Callback_1412E1DA0()
    {
        if (Target_1412E1DA0* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct LobbyV1Impl;
struct Impl_1412E1DA0
{
    LobbyV1Impl* pLobby;                    // 0x00
    unsigned long long nRequest;            // 0x08
};
// The captured words as the caller makes them, 16-byte aligned (the original loads both with one movaps).
struct alignas(16) Capture_1412E1DA0 : Impl_1412E1DA0
{
    Capture_1412E1DA0(LobbyV1Impl* p, unsigned long long n) { pLobby = p; nRequest = n; }
};
struct ImplBase_1412E1DA0
{
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Visit();   // 0x00000001412E3B50
    virtual void* MoveTo(void* pTo);   // 0x000000014005F0C0
    virtual void* CopyTo(void* pTo);   // 0x00000001412E3B30
};
struct Functor_1412E1DA0 : ImplBase_1412E1DA0, Impl_1412E1DA0
{
    Functor_1412E1DA0(const Impl_1412E1DA0& t) : Impl_1412E1DA0(t) {}
};
struct Handler_1412E1DA0 : Callback_1412E1DA0
{
    Handler_1412E1DA0(const Impl_1412E1DA0& t) { ::new ((void*)&nTagged) Functor_1412E1DA0(t); }
};

extern const char g_00000001417120A0[];   // 0x00000001417120A0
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

struct Object_14137B9C0
{
    const void* pVtbl;                      // 0x00
    char tUnknownFields[0x28];              // 0x08
    unsigned int aHasBits[1];               // 0x30
    int nCachedSize;                        // 0x34
    unsigned long long nLobbyId;            // 0x38
    String_1400357E0* pBattleTag;           // 0x40
    void* pUnk48;                           // 0x48
    int nUserId;                            // 0x50

    Object_14137B9C0();   // 0x000000014137B9C0
};
struct InviteRequest_1412E1DA0 : Object_14137B9C0
{
    InviteRequest_1412E1DA0() { pVtbl = g_00000001417120A0; }
    ~InviteRequest_1412E1DA0();   // 0x000000014137BA30
    void set_lobby_id(unsigned long long n)
    {
        aHasBits[0] |= 1;
        nLobbyId = n;
    }
    void set_battle_tag(const char* szText)
    {
        aHasBits[0] |= 4;
        if (pBattleTag == GetEmptyStringAlreadyInited())
            pBattleTag = new String_1400357E0;
        pBattleTag->assign(szText);
    }
};

struct ILock_1412E1DA0
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};
struct Guard_1412E1DA0
{
    ILock_1412E1DA0* pLock;

    Guard_1412E1DA0(ILock_1412E1DA0* p) : pLock(p) { pLock->Lock(false); }
    ~Guard_1412E1DA0() { pLock->Unlock(); }
};
struct Lobby_1412E1DA0
{
    char unk0x00[0x14];
    bool bOwner;                            // 0x14
};
struct Node_1412E1DA0
{
    Node_1412E1DA0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Lobby_1412E1DA0* pLobby;                // 0x10
};
struct Iterator_1412E1DA0
{
    Node_1412E1DA0* pNode;                  // 0x00
    Node_1412E1DA0** ppBucket;              // 0x08
    Node_1412E1DA0** ppEnd;                 // 0x10
};
struct Map_1412E1DA0
{
    unsigned long long aUnknown[5];

    Iterator_1412E1DA0 find(unsigned long long nKey);   // 0x00000001412E2A20
    Node_1412E1DA0* Lookup(unsigned long long nKey)
    {
        const Iterator_1412E1DA0 tFound = find(nKey);
        return tFound.pNode;
    }
};
struct Client_1412E1DA0
{
    void* pVtbl;                            // 0x00
    void* aUnknown[3];

    void InviteToLobby(InviteRequest_1412E1DA0* pRequest, Callback_1412E1DA0& tHandler);   // 0x0000000141372CA0
};
struct Listener_1412E1DA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void OnError(unsigned long long nRequest, unsigned long long nError, const char* szText);
};
struct LobbyV1Impl
{
    void* pVtbl;                            // 0x00
    Client_1412E1DA0 tClient;               // 0x08
    ILock_1412E1DA0* pLock;                 // 0x28
    Listener_1412E1DA0 tListener;           // 0x30
    char unk0x38[0x38];
    bool bConnected;                        // 0x70
    Map_1412E1DA0 tLobbies;                 // 0x78

    void InviteToLobbyByBattleTag(unsigned long long nRequest, unsigned long long nLobbyId, const char* szBattleTag);
};

// 0x00000001412E1DA0
void LobbyV1Impl::InviteToLobbyByBattleTag(unsigned long long nRequest, unsigned long long nLobbyId, const char* szBattleTag)
{
    Guard_1412E1DA0 tGuard(pLock);
    if (!bConnected)
    {
        tListener.OnError(nRequest, 0x50000000Cull, "[INTERNAL] Not Connected");
        return;
    }
    Node_1412E1DA0* const pNode = tLobbies.Lookup(nLobbyId);
    if (!pNode)
    {
        tListener.OnError(nRequest, 0x500000007ull, "[INTERNAL] Invalid Id");
        return;
    }
    if (!pNode->pLobby->bOwner)
    {
        tListener.OnError(nRequest, 0x500000019ull, "[INTERNAL] Not Owner");
        return;
    }
    InviteRequest_1412E1DA0 tRequest;
    tRequest.set_lobby_id(nLobbyId);
    tRequest.set_battle_tag(szBattleTag);
    tClient.InviteToLobby(&tRequest, Handler_1412E1DA0(Capture_1412E1DA0(this, nRequest)));
}
