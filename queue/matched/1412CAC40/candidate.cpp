struct Dispatcher_1412CAC40
{
    char unk0x00[0x20];
    bool bAlternate;                        // 0x20
};

void sub_00000001412CAC80(Dispatcher_1412CAC40* pThis, void* pA, void* pB, void* pC, void* pD, void* pE, unsigned char nFlag);   // 0x00000001412CAC80
void sub_00000001412CB1F0(Dispatcher_1412CAC40* pThis, void* pA, void* pB, void* pC, void* pD, void* pE, unsigned char nFlag);   // 0x00000001412CB1F0

// 0x00000001412CAC40
void sub_00000001412CAC40(Dispatcher_1412CAC40* pThis, void* pA, void* pB, void* pC, void* pD, void* pE, unsigned char nFlag)
{
    if (pThis->bAlternate)
        sub_00000001412CAC80(pThis, pA, pB, pC, pD, pE, nFlag);
    else
        sub_00000001412CB1F0(pThis, pA, pB, pC, pD, pE, nFlag);
}
