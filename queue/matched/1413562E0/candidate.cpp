struct Dispatcher_1413562E0
{
    char unk0x00[0x20];
    bool bAlternate;                        // 0x20
};

void sub_0000000141356320(Dispatcher_1413562E0* pThis, void* pA, void* pB, void* pC, void* pD, void* pE, unsigned char nFlag);   // 0x0000000141356320
void sub_0000000141356890(Dispatcher_1413562E0* pThis, void* pA, void* pB, void* pC, void* pD, void* pE, unsigned char nFlag);   // 0x0000000141356890

// 0x00000001413562E0
void sub_00000001413562E0(Dispatcher_1413562E0* pThis, void* pA, void* pB, void* pC, void* pD, void* pE, unsigned char nFlag)
{
    if (pThis->bAlternate)
        sub_0000000141356320(pThis, pA, pB, pC, pD, pE, nFlag);
    else
        sub_0000000141356890(pThis, pA, pB, pC, pD, pE, nFlag);
}
