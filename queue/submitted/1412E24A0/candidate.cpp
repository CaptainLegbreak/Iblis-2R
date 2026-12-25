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
// Blizzard's string with its 16-byte inline buffer.
struct String_1400357E0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10  negative: pData is the inline buffer
    char aBuffer[16];                       // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Fll;
        *pData = 0;
    }
    ~String_1400357E0()
    {
        if (nCapacity >= 0)
        {
            char* const p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

union Tagged14005F1C0;
void sub_000000014005EF70(Tagged14005F1C0* pTagged);   // 0x000000014005EF70
struct Target_1412E24A0
{
    virtual void Destroy(int nFlags);
};
// A callable kept inline, its vtable first, or on the heap behind a pointer whose lowest bit is set.
struct Callback_1412E24A0
{
    union
    {
        unsigned char bHeap : 1;
        unsigned long long nTagged;         // 0x00
    };
    char aStorage[0x20];                    // 0x08

    Target_1412E24A0* Get()
    {
        return bHeap ? reinterpret_cast<Target_1412E24A0*>(nTagged & ~1ull) : reinterpret_cast<Target_1412E24A0*>(this);
    }
    ~Callback_1412E24A0()
    {
        if (Target_1412E24A0* p = Get())
        {
            p->Destroy(0);
            sub_000000014005EF70(reinterpret_cast<Tagged14005F1C0*>(this));
        }
    }
};
struct LobbyV1Impl;
struct Impl_1412E24A0
{
    LobbyV1Impl* pLobby;                    // 0x00
    unsigned long long nRequest;            // 0x08
};
// The captured words as the caller makes them, 16-byte aligned (the original loads both with one movaps).
struct alignas(16) Capture_1412E24A0 : Impl_1412E24A0
{
    Capture_1412E24A0(LobbyV1Impl* p, unsigned long long n) { pLobby = p; nRequest = n; }
};
struct ImplBase_1412E24A0
{
    virtual void Destroy(int nFlags);   // 0x000000014005F110
    virtual void Call();   // 0x00000001412E3A70
    virtual void* MoveTo(void* pTo);   // 0x000000014005F0C0
    virtual void* CopyTo(void* pTo);   // 0x00000001412E3A50
};
struct Functor_1412E24A0 : ImplBase_1412E24A0, Impl_1412E24A0
{
    Functor_1412E24A0(const Impl_1412E24A0& t) : Impl_1412E24A0(t) {}
};
struct Handler_1412E24A0 : Callback_1412E24A0
{
    Handler_1412E24A0(const Impl_1412E24A0& t) { ::new ((void*)&nTagged) Functor_1412E24A0(t); }
};

struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
struct Object_14148D950;
void sub_00000001412D5900(Object_14148D950* pThis, const char* pValue);   // 0x00000001412D5900
struct Writer_1414638A0;
void sub_00000001412DF300(Writer_1414638A0* pThis, const char* pValue);   // 0x00000001412DF300
struct Attribute_1412E24A0
{
    void set_name(const char* szText) { sub_00000001412D5900(reinterpret_cast<Object_14148D950*>(this), szText); }
    void set_value(const char* szText) { sub_00000001412DF300(reinterpret_cast<Writer_1414638A0*>(this), szText); }
};
struct Message_1412E38F0;
struct RepeatedPtrField_1412E38F0;
Message_1412E38F0* sub_00000001412E38F0(RepeatedPtrField_1412E38F0* pField);   // 0x00000001412E38F0
struct Attributes_1412E24A0
{
    void** ppElements;                      // 0x00
    int nSize;                              // 0x08
    int nAllocated;                         // 0x0C
    int nCapacity;                          // 0x10

    Attributes_1412E24A0() : ppElements(nullptr), nSize(0), nAllocated(0), nCapacity(0) {}
    ~Attributes_1412E24A0() { sub_00000001406B4820(reinterpret_cast<Array_1406B4820*>(this)); }
    Attribute_1412E24A0* Add() { return reinterpret_cast<Attribute_1412E24A0*>(sub_00000001412E38F0(reinterpret_cast<RepeatedPtrField_1412E38F0*>(this))); }
};
extern const char g_000000014167F0C8[];   // 0x000000014167F0C8
extern const char g_000000014171EEF0[];   // 0x000000014171EEF0
struct MessageLite_1412E24A0
{
    const void* pVtbl;                      // 0x00

    MessageLite_1412E24A0() {}
    MessageLite_1412E24A0(const void* p) : pVtbl(p) {}
    ~MessageLite_1412E24A0() { pVtbl = g_000000014167F0C8; }
};
struct SetLobbyMemberMetaInfoRequest_1412E24A0 : MessageLite_1412E24A0
{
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
    Attributes_1412E24A0 tAttributes;       // 0x40

    SetLobbyMemberMetaInfoRequest_1412E24A0() : MessageLite_1412E24A0(g_000000014171EEF0)
    {
        
        nBitsAndSize = 0;
        nLobbyId = 0;
    }
    Attribute_1412E24A0* add_attribute() { return tAttributes.Add(); }
    ~SetLobbyMemberMetaInfoRequest_1412E24A0() { pVtbl = g_000000014171EEF0; }
    void set_lobby_id(unsigned long long n)
    {
        aHasBits[0] |= 1;
        nLobbyId = n;
    }
};
struct IAttribute_1412E24A0
{
    virtual void Slot0();
    virtual const char* GetName();
    virtual const char* GetValue();
};
struct IAttributeList_1412E24A0
{
    virtual void Slot0();
    virtual unsigned short GetCount();
    virtual IAttribute_1412E24A0** GetAttributes();
};

struct ILock_1412E24A0
{
    virtual void Slot0();
    virtual void Lock(bool bShared);
    virtual void Unlock();
};
struct Guard_1412E24A0
{
    ILock_1412E24A0* pLock;

    Guard_1412E24A0(ILock_1412E24A0* p) : pLock(p) { pLock->Lock(false); }
    ~Guard_1412E24A0() { pLock->Unlock(); }
};
struct Lobby_1412E24A0
{
    char unk0x00[0x14];
    bool bOwner;                            // 0x14
};
struct Node_1412E24A0
{
    Node_1412E24A0* pNext;                  // 0x00
    unsigned long long nKey;                // 0x08
    Lobby_1412E24A0* pLobby;                // 0x10
};
struct Iterator_1412E24A0
{
    Node_1412E24A0* pNode;                  // 0x00
    Node_1412E24A0** ppBucket;              // 0x08
    Node_1412E24A0** ppEnd;                 // 0x10
};
struct Map_1412E24A0
{
    unsigned long long aUnknown[5];

    Iterator_1412E24A0 find(unsigned long long nKey);   // 0x00000001412E2A20
    Node_1412E24A0* Lookup(unsigned long long nKey)
    {
        const Iterator_1412E24A0 tFound = find(nKey);
        return tFound.pNode;
    }
};
struct Client_1412E24A0
{
    void* pVtbl;                            // 0x00
    void* aUnknown[3];

    void SetLobbyMemberMetaInfo(SetLobbyMemberMetaInfoRequest_1412E24A0* pRequest, Callback_1412E24A0& tHandler);   // 0x0000000141372EC0
};
struct Listener_1412E24A0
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
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void OnError(unsigned long long nRequest, unsigned long long nError, const char* szText);
};
struct LobbyV1Impl
{
    void* pVtbl;                            // 0x00
    Client_1412E24A0 tClient;               // 0x08
    ILock_1412E24A0* pLock;                 // 0x28
    Listener_1412E24A0 tListener;           // 0x30
    char unk0x38[0x38];
    bool bConnected;                        // 0x70
    Map_1412E24A0 tLobbies;                 // 0x78

    void SetLobbyMemberMetaInfo(unsigned long long nRequest, unsigned long long nLobbyId, IAttributeList_1412E24A0* pAttributes);
};

// 0x00000001412E24A0
void LobbyV1Impl::SetLobbyMemberMetaInfo(unsigned long long nRequest, unsigned long long nLobbyId, IAttributeList_1412E24A0* pAttributes)
{
    Guard_1412E24A0 tGuard(pLock);
    if (!bConnected)
    {
        tListener.OnError(nRequest, 0x50000000Cull, "[INTERNAL] Not Connected");
        return;
    }
    Node_1412E24A0* const pNode = tLobbies.Lookup(nLobbyId);
    if (!pNode)
    {
        tListener.OnError(nRequest, 0x500000007ull, "[INTERNAL] Invalid Id");
        return;
    }
    IAttribute_1412E24A0** const ppAttributes = pAttributes->GetAttributes();
    SetLobbyMemberMetaInfoRequest_1412E24A0 tRequest;
    tRequest.set_lobby_id(nLobbyId);
    for (unsigned int i = 0; i < pAttributes->GetCount(); ++i)
    {
        Attribute_1412E24A0* const pAttribute = tRequest.tAttributes.Add();
        pAttribute->set_name(ppAttributes[i]->GetName());
        pAttribute->set_value(ppAttributes[i]->GetValue());
    }
    tClient.SetLobbyMemberMetaInfo(&tRequest, Handler_1412E24A0(Capture_1412E24A0(this, nRequest)));
}
