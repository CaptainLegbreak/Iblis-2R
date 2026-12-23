struct Tact_140B2DC00
{
    void* pTarget;                  // 0x00
};

void sub_0000000140B75620(void* pTarget, void* pData);   // 0x0000000140B75620
void sub_0000000140B2DC00(Tact_140B2DC00* pTact, long long nOp);   // 0x0000000140B2DC00

struct Event_140B3EBB0
{
    char _pad00[0x10];
    Tact_140B2DC00* pLink;          // 0x10
    char _pad18[0x40 - 0x18];
    unsigned char nType;            // 0x40
    char _pad41[0xB8 - 0x41];
    void* pFirst;                   // 0xB8
    void* pSecond;                  // 0xC0
};

// 0x0000000140B3EBB0
void sub_0000000140B3EBB0(Event_140B3EBB0* pEvent)
{
    switch (pEvent->nType)
    {
    case 1:
    case 4:
        sub_0000000140B75620(pEvent->pLink->pTarget, pEvent->pFirst);
        break;
    case 3:
        sub_0000000140B2DC00(pEvent->pLink, (long long)pEvent->pSecond);
        break;
    }
}
