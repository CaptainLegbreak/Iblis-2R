extern "C" void __stosb(unsigned char* pDest, unsigned char nValue, unsigned __int64 nCount);
#pragma intrinsic(__stosb)

struct D2Owned1414410C0Strc
{
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06(int nFlags);
};

struct D2Object1414410C0Strc
{
    void* p0;                           // 0x00
    void* p8;                           // 0x08
    unsigned char* pBegin;              // 0x10
    unsigned char* pEnd;                // 0x18
    unsigned char* pCapacity;           // 0x20
    void* p28;                          // 0x28
    D2Owned1414410C0Strc* pOwned;       // 0x30
};

void sub_000000014157AA04(void* pMemory);   // 0x000000014157AA04
// iblis: differs this caller passes the buffer to free in rcx

// Releases the owned object, then wipes and frees the buffer.
// 0x00000001414410C0
void sub_00000001414410C0(D2Object1414410C0Strc* pObject)
{
    if (pObject->pOwned)
    {
        pObject->pOwned->Virtual06(1);
    }
    unsigned char* pBegin = pObject->pBegin;
    if (pBegin)
    {
        __stosb(pBegin, 0, pObject->pCapacity - pBegin);
        sub_000000014157AA04(pBegin);
        pObject->pBegin = nullptr;
        pObject->pEnd = nullptr;
        pObject->pCapacity = nullptr;
    }
}
