struct Tact_140AB3C20
{
    void* pTarget;                  // 0x00
};

void sub_0000000140AFB6B0(void* pTarget, void* pData);   // 0x0000000140AFB6B0
void sub_0000000140AB3C20(Tact_140AB3C20* pTact, long long nOp);   // 0x0000000140AB3C20

struct Event_140AC4BF0
{
    char _pad00[0x10];
    Tact_140AB3C20* pLink;          // 0x10
    char _pad18[0x40 - 0x18];
    unsigned char nType;            // 0x40
    char _pad41[0xB8 - 0x41];
    void* pFirst;                   // 0xB8
    void* pSecond;                  // 0xC0
};

// 0x0000000140AC4BF0
void sub_0000000140AC4BF0(Event_140AC4BF0* pEvent)
{
    switch (pEvent->nType)
    {
    case 1:
    case 4:
        sub_0000000140AFB6B0(pEvent->pLink->pTarget, pEvent->pFirst);
        break;
    case 3:
        sub_0000000140AB3C20(pEvent->pLink, (long long)pEvent->pSecond);
        break;
    }
}
