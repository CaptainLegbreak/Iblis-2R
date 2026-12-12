extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);

struct Inner_14085B900
{
    char aData[0x8];   // 0x00
};

struct Object_14085B900
{
    void* p0;                    // 0x00
    char pad_0008[0x10];         // 0x08
    void* p18;                   // 0x18
    int n20;                     // 0x20
    char pad_0024[0x4];          // 0x24
    Inner_14085B900 tInner;      // 0x28
    void* aPair[2];              // 0x30
    unsigned char aBlock[0xa0];  // 0x40
};

void sub_0000000140152CC0(Inner_14085B900* pInner);   // 0x0000000140152CC0

// 0x000000014085B900
Object_14085B900* sub_000000014085B900(Object_14085B900* pObject)
{
    pObject->p0 = nullptr;
    memset(pObject->aBlock, 0, sizeof(pObject->aBlock));
    pObject->p18 = nullptr;
    pObject->n20 = 0;
    sub_0000000140152CC0(&pObject->tInner);
    memset(pObject->aPair, 0, sizeof(pObject->aPair));
    return pObject;
}
