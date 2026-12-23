typedef unsigned long long size_t;
extern "C" void* memset(void*, int, size_t);   // 0x0000000141571240

struct Inner_14149A0A0
{
    char aPad00[0x20];
    void* p20;                    // 0x20
    void* p28;                    // 0x28
    char aPad30[0x08];
    void* p38;                    // 0x38
    void* p40;                    // 0x40
    char aPad48[0x08];
    void* p50;                    // 0x50
    void* p58;                    // 0x58
    char aPad60[0x98 - 0x60];
    void* p98;                    // 0x98
    void* pA0;                    // 0xA0
};

struct Outer_14149A0A0
{
    char aPad00[0x38];
    Inner_14149A0A0* pInner;      // 0x38
};

// 0x000000014149A0A0
void sub_000000014149A0A0(Outer_14149A0A0* pThis)
{
    Inner_14149A0A0* pInner = pThis->pInner;
    size_t nLength = (size_t)((char*)pInner->p28 - (char*)pInner->p20);
    if (nLength)
        memset(pInner->p20, 0, nLength);
    pInner->p40 = pInner->p38;
    pInner->p58 = pInner->p50;
    pInner->p98 = nullptr;
    pInner->pA0 = nullptr;
}
