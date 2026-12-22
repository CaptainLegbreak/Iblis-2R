// iblis: std:c++17
#include <new>

// A 0x38-byte element copied as plain data.
struct Element_140533390
{
    unsigned long long aValues[7];
};

struct Vector_140533390
{
    Element_140533390* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x0000000140533390
};

struct Target_14052A8C0
{
    char pad0x00[0x90];
    void* p90;                                  // 0x90
};

struct Request_14052A8C0
{
    void* pSource;                              // 0x00
    Target_14052A8C0* pTarget;                  // 0x08
    void* pData;                                // 0x10
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C
    int n20;                                    // 0x20
};

// A queued request: kind 0, the target's handle and the request's fields.
struct Pending_14052A8C0
{
    int nKind;                                  // 0x00
    void* pHandle;                              // 0x08
    void* pSource;                              // 0x10
    Target_14052A8C0* pTarget;                  // 0x18
    void* pData;                                // 0x20
    int n28;                                    // 0x28
    int n2C;                                    // 0x2C
    int n30;                                    // 0x30
};

struct PendingVector_14052A8C0 : Vector_140533390
{
    void PushBack(const Pending_14052A8C0& tValue)
    {
        long long nIndex = &tValue - (Pending_14052A8C0*)pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        unsigned long long nCount = nSize;
        Pending_14052A8C0* pItems = (Pending_14052A8C0*)pData;
        Pending_14052A8C0* pDst = pItems + nCount;
        if ((unsigned long long)nIndex < nCount)
            new (pDst) Pending_14052A8C0(pItems[nIndex]);
        else
            new (pDst) Pending_14052A8C0(tValue);
        ++nSize;
    }
};

struct Queue_14052A8C0
{
    char pad0x000[0xF28];
    PendingVector_14052A8C0 tPending;           // 0xF28

    void sub_000000014052A8C0(const Request_14052A8C0& tRequest);
};

// Queues the request as a kind-0 entry.
// 0x000000014052A8C0
void Queue_14052A8C0::sub_000000014052A8C0(const Request_14052A8C0& tRequest)
{
    Pending_14052A8C0 tEntry;
    tEntry.nKind = 0;
    tEntry.pHandle = tRequest.pTarget->p90;
    tEntry.pSource = tRequest.pSource;
    tEntry.pTarget = tRequest.pTarget;
    tEntry.pData = tRequest.pData;
    tEntry.n28 = tRequest.n18;
    tEntry.n2C = tRequest.n1C;
    tEntry.n30 = tRequest.n20;
    tPending.PushBack(tEntry);
}
