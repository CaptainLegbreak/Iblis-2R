#include <iso646.h>
// iblis: std:c++17
typedef unsigned long long U64;

struct ILock_1412F2F50
{
    virtual void Slot0();
    virtual void Lock(int nFlags);          // 0x08
    virtual void Unlock();                  // 0x10
};

struct Guard_1412F2F50
{
    ILock_1412F2F50* pLock;                 // 0x00

    Guard_1412F2F50(ILock_1412F2F50* p) : pLock(p) { p->Lock(0); }
    ~Guard_1412F2F50() { pLock->Unlock(); }
};

struct String_1412F2F50
{
    char* pData;                            // 0x00
    U64 nSize;                              // 0x08
    U64 nCapacity;                          // 0x10
    char aBuffer[16];                       // 0x18

    String_1412F2F50()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    } 
};

struct Address_1412F2F50
{
    int nKind;                              // 0x00
    String_1412F2F50 tName;                 // 0x08
    unsigned int nHigh;                     // 0x30
    unsigned short nLow;                    // 0x34

    Address_1412F2F50(U64 nId) { nKind = 2; nHigh = (unsigned int)(nId >> 32); nLow = (unsigned short)nId; } 
};

struct IHook_1412F2F50
{
    virtual void Slot0();
    virtual bool Handle(const Address_1412F2F50* pAddress, const void* pData, U64 nSize);   // 0x08
};

struct IPeer_1412F2F50
{
    virtual bool IsOpen();                  // 0x00
    virtual void Slot1();
    virtual void Receive(const void* pData, U64 nSize);   // 0x10
};

struct Node_1412F2F50
{
    Node_1412F2F50* pNext;                  // 0x00
    U64 nKey;                               // 0x08
    void* unk0x10;                          // 0x10
    void* unk0x18;                          // 0x18
    IPeer_1412F2F50* pPeer;                 // 0x20
};

struct Map_1412F2F50
{
    U64 nBuckets;                           // 0x00
    Node_1412F2F50** ppBuckets;             // 0x08

    static U64 Hash(U64 k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1412F2F50* Find(const U64& nKey) const
    {
        if (!ppBuckets)
            return nullptr;
        Node_1412F2F50** ppLink = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1412F2F50* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppLink = &pNode->pNext;
        return *ppLink;
    }
};

struct Host_1412F2F50
{
    char unk0x000[0x20];
    ILock_1412F2F50* pLock;                 // 0x020
    char unk0x028[0x268 - 0x28];
    IHook_1412F2F50* pHook;                 // 0x268
    char unk0x270[0x3F8 - 0x270];
    Map_1412F2F50 tPeers;                   // 0x3F8

    bool sub_00000001412F2F50(U64 nPeer, const void* pData, U64 nSize);
};

// Hands received data to the hook, if there is one, and otherwise to the open peer with this id. Returns whether
// anyone took it.
// 0x00000001412F2F50
bool Host_1412F2F50::sub_00000001412F2F50(U64 nPeer, const void* pData, U64 nSize)
{
    Guard_1412F2F50 tGuard(pLock);
    if (pHook && pHook->Handle(&Address_1412F2F50(nPeer), pData, nSize))
        return true;
    Node_1412F2F50* pNode = tPeers.Find(nPeer);
    if (!pNode or !pNode->pPeer->IsOpen())
        return false;
    pNode->pPeer->Receive(pData, nSize);
    return true;
}
