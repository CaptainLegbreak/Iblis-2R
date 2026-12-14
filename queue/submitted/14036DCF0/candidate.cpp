#include "D2Assert.h"



struct Owner_14036DCF0
{
    char aUnk000[0x138];
    char* pFirst;                   // 0x138
    char aUnk140[0x170 - 0x140];
    int nTimestamp;                 // 0x170
};

struct Counter_14036DCF0
{
    char aUnk00[8];
    long long nCount;               // 0x08
};

struct Event_14036DCF0
{
    char aUnk00[8];
    int nId;                        // 0x08
    char aUnk0C[4];
    Counter_14036DCF0* pCounter;    // 0x10
};

// 0x000000014036DCF0
void sub_000000014036DCF0(Event_14036DCF0* pEvent, Owner_14036DCF0** ppOwner)
{
    Owner_14036DCF0* pOwner = *ppOwner;
    int nId = pEvent->nId;
    D2_ASSERT(pOwner);
    for (char* p = pOwner->pFirst; p; p = *reinterpret_cast<char**>(p + 0x658))
    {
        if (*reinterpret_cast<int*>(p) == nId)
        {
            --pEvent->pCounter->nCount;
            int nTimestamp = pOwner->nTimestamp;
            --*reinterpret_cast<char*>(p + 0x9A4);
            *reinterpret_cast<int*>(p + 0x9A0) = nTimestamp;
            return;
        }
    }
}
