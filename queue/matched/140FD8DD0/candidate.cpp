extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Desc_140FD8DD0
{
    unsigned char* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nStride;                   // 0x0C
};

class Op_140FD8DD0
{
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool Apply(Desc_140FD8DD0* pFirst, Desc_140FD8DD0* pSecond, Desc_140FD8DD0* pOut);
};

class Factory_140FD8DD0
{
public:
    virtual void Slot0();
    virtual Op_140FD8DD0* Create();
};

// Combines two inputs into pOut through the factory's operation, or clears pOut when there is none or it fails.
// 0x0000000140FD8DD0
void sub_0000000140FD8DD0(Desc_140FD8DD0* pOut, Factory_140FD8DD0* pFactory, Desc_140FD8DD0* pFirst, Desc_140FD8DD0* pSecond)
{
    Op_140FD8DD0* pOp = pFactory->Create();
    unsigned int nCount = pOut->nCount;
    if (pOp)
    {
        Desc_140FD8DD0 tOut;
        tOut.pData = pOut->pData;
        tOut.nCount = nCount;
        tOut.nStride = pOut->nStride;
        Desc_140FD8DD0 tFirst;
        tFirst.pData = pFirst->pData;
        tFirst.nCount = nCount;
        tFirst.nStride = pFirst->nStride;
        Desc_140FD8DD0 tSecond;
        tSecond.pData = pSecond->pData;
        tSecond.nCount = nCount;
        tSecond.nStride = pSecond->nStride;
        if (pOp->Apply(&tFirst, &tSecond, &tOut))
            return;
    }
    unsigned int nSize = nCount * pOut->nStride;
    memset(pOut->pData, 0, nSize > 4 ? nSize : 4);
}
