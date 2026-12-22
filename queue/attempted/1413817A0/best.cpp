#include <iso646.h>
// iblis: std:c++17
typedef unsigned long long U64;

struct ILock_1413817A0
{
    virtual void Slot0();
    virtual void Lock(int nFlags);          // 0x08
    virtual void Unlock();                  // 0x10
};

struct Guard_1413817A0
{
    ILock_1413817A0* pLock;                 // 0x00

    Guard_1413817A0(ILock_1413817A0* p) : pLock(p) { p->Lock(0); }
    ~Guard_1413817A0() { pLock->Unlock(); }
};

struct String_1413817A0
{
    char* pData;                            // 0x00
    U64 nSize;                              // 0x08
    U64 nCapacity;                          // 0x10
    char aBuffer[16];                       // 0x18

    String_1413817A0()
    {
        nSize = 0;
        pData = aBuffer;
        nCapacity = 0x800000000000000Full;
        pData[0] = 0;
    } 
};

struct Address_1413817A0
{
    int nKind;                              // 0x00
    String_1413817A0 tName;                 // 0x08
    unsigned int nHigh;                     // 0x30
    unsigned short nLow;                    // 0x34

    Address_1413817A0(U64 nId) { nKind = 2; nHigh = (unsigned int)(nId >> 32); nLow = (unsigned short)nId; } 
};

struct IHook_1413817A0
{
    virtual void Slot0();
    virtual bool Handle(const Address_1413817A0* pAddress, const void* pData, U64 nSize);   // 0x08
};

struct IPeer_1413817A0
{
    virtual bool IsOpen();                  // 0x00
    virtual void Slot1();
    virtual void Receive(const void* pData, U64 nSize);   // 0x10
};

struct Node_1413817A0
{
    Node_1413817A0* pNext;                  // 0x00
    U64 nKey;                               // 0x08
    void* unk0x10;                          // 0x10
    void* unk0x18;                          // 0x18
    IPeer_1413817A0* pPeer;                 // 0x20
};

struct Map_1413817A0
{
    U64 nBuckets;                           // 0x00
    Node_1413817A0** ppBuckets;             // 0x08

    static U64 Hash(U64 k)
    {
        k ^= k >> 33;
        k *= 0xFF51AFD7ED558CCDull;
        k ^= k >> 33;
        k *= 0xC4CEB9FE1A85EC53ull;
        k ^= k >> 33;
        return k;
    }

    Node_1413817A0* Find(const U64& nKey) const
    {
        if (!ppBuckets)
            return nullptr;
        Node_1413817A0** ppLink = &ppBuckets[Hash(nKey) & (nBuckets - 1)];
        for (Node_1413817A0* pNode = *ppLink; pNode && nKey != pNode->nKey; pNode = pNode->pNext)
            ppLink = &pNode->pNext;
        return *ppLink;
    }
};

struct Host_1413817A0
{
    char unk0x000[0x20];
    ILock_1413817A0* pLock;                 // 0x020
    char unk0x028[0x268 - 0x28];
    IHook_1413817A0* pHook;                 // 0x268
    char unk0x270[0x3F8 - 0x270];
    Map_1413817A0 tPeers;                   // 0x3F8

    bool sub_00000001413817A0(U64 nPeer, const void* pData, U64 nSize);
};

// Hands received data to the hook, if there is one, and otherwise to the open peer with this id. Returns whether
// anyone took it.
// 0x00000001413817A0
bool Host_1413817A0::sub_00000001413817A0(U64 nPeer, const void* pData, U64 nSize)
{
    Guard_1413817A0 tGuard(pLock);
    if (pHook && pHook->Handle(&Address_1413817A0(nPeer), pData, nSize))
        return true;
    Node_1413817A0* pNode = tPeers.Find(nPeer);
    if (!pNode or !pNode->pPeer->IsOpen())
        return false;
    pNode->pPeer->Receive(pData, nSize);
    return true;
}
