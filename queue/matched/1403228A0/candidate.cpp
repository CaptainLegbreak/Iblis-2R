#include "D2Assert.h"



struct Owner_1403228A0
{
    char aUnk000[0x138];
    char* pFirst;                   // 0x138
    char aUnk140[0x170 - 0x140];
    int nTimestamp;                 // 0x170
};

struct Counter_1403228A0
{
    char aUnk00[8];
    long long nCount;               // 0x08
};

struct Event_1403228A0
{
    char aUnk00[8];
    int nId;                        // 0x08
    char aUnk0C[4];
    Counter_1403228A0* pCounter;    // 0x10
};

// 0x00000001403228A0
void sub_00000001403228A0(Event_1403228A0* pEvent, Owner_1403228A0** ppOwner)
{
    Owner_1403228A0* pOwner = *ppOwner;
    int nId = pEvent->nId;
    D2_ASSERT(pOwner);
    for (char* p = pOwner->pFirst; p; p = *reinterpret_cast<char**>(p + 0x628))
    {
        if (*reinterpret_cast<int*>(p) == nId)
        {
            --pEvent->pCounter->nCount;
            int nTimestamp = pOwner->nTimestamp;
            --*reinterpret_cast<char*>(p + 0x974);
            *reinterpret_cast<int*>(p + 0x970) = nTimestamp;
            return;
        }
    }
}
