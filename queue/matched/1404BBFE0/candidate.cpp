// iblis: std:c++17
#include <new>

// A 0x38-byte element copied as plain data.
struct Element_1404C4AF0
{
    unsigned long long aValues[7];
};

struct Vector_1404C4AF0
{
    Element_1404C4AF0* pData;                   // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    void Reserve(unsigned long long nRequired);   // 0x00000001404C4AF0
};

struct Target_1404BBFE0
{
    char pad0x00[0x90];
    void* p90;                                  // 0x90
};

struct Request_1404BBFE0
{
    void* pSource;                              // 0x00
    Target_1404BBFE0* pTarget;                  // 0x08
    void* pData;                                // 0x10
    int n18;                                    // 0x18
    int n1C;                                    // 0x1C
    int n20;                                    // 0x20
};

// A queued request: kind 0, the target's handle and the request's fields.
struct Pending_1404BBFE0
{
    int nKind;                                  // 0x00
    void* pHandle;                              // 0x08
    void* pSource;                              // 0x10
    Target_1404BBFE0* pTarget;                  // 0x18
    void* pData;                                // 0x20
    int n28;                                    // 0x28
    int n2C;                                    // 0x2C
    int n30;                                    // 0x30
};

struct PendingVector_1404BBFE0 : Vector_1404C4AF0
{
    void PushBack(const Pending_1404BBFE0& tValue)
    {
        long long nIndex = &tValue - (Pending_1404BBFE0*)pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        unsigned long long nCount = nSize;
        Pending_1404BBFE0* pItems = (Pending_1404BBFE0*)pData;
        Pending_1404BBFE0* pDst = pItems + nCount;
        if ((unsigned long long)nIndex < nCount)
            new (pDst) Pending_1404BBFE0(pItems[nIndex]);
        else
            new (pDst) Pending_1404BBFE0(tValue);
        ++nSize;
    }
};

struct Queue_1404BBFE0
{
    char pad0x000[0xF28];
    PendingVector_1404BBFE0 tPending;           // 0xF28

    void sub_00000001404BBFE0(const Request_1404BBFE0& tRequest);
};

// Queues the request as a kind-0 entry.
// 0x00000001404BBFE0
void Queue_1404BBFE0::sub_00000001404BBFE0(const Request_1404BBFE0& tRequest)
{
    Pending_1404BBFE0 tEntry;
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
