extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct IAllocator_140674900
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
};

extern char g_0000000141A87F18[];   // 0x0000000141A87F18
extern const char g_0000000141796620[];   // 0x0000000141796620
void* sub_0000000140CBE440(void* pMemory, void* pArg1, void* pArg2);   // 0x0000000140CBE440

struct Object_140CC6100
{
    const void* pVtbl;
    char aBase[0xAC8];
    char* pText;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[16];
    int nAF8;
    int nAFC;
    bool bB00;
    int nB04;
    int nB08;
};

// 0x0000000140CC6100
Object_140CC6100* sub_0000000140CC6100(void* pUnused, void* pFirst, void* pSecond)
{
    auto pHeap = reinterpret_cast<IAllocator_140674900*>(g_0000000141A87F18);
    auto pObject = static_cast<Object_140CC6100*>(pHeap->Alloc(sizeof(Object_140CC6100), 4));
    if (pObject)
    {
        sub_0000000140CBE440(pObject, pFirst, pSecond);
        pObject->pVtbl = g_0000000141796620;
        pObject->pText = pObject->aInline;
        pObject->nSize = 0;
        pObject->nCapacity = 0x800000000000000FULL;
        pObject->aInline[0] = 0;
        _ReadWriteBarrier();
        pObject->bB00 = false;
        pObject->nB04 = 0;
        pObject->nB08 = 0;
        pObject->nAF8 = 2;
        pObject->nAFC = 3;
        return pObject;
    }
    return nullptr;
}
