struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct ByteVector_1400E84F0 { char* pData; unsigned long long nSize; };
unsigned char* sub_0000000140208540(ByteVector_1400E84F0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast);   // 0x0000000140208540

struct Shared_00000001412D41A0
{
    char _pad00[0x30];
    ByteVector_1400E84F0 tBuffer;   // 0x30
    char _pad40[0x20];
    _RTL_SRWLOCK lock;                 // 0x60
};

void sub_00000001412D5110(Shared_00000001412D41A0* pShared);   // 0x00000001412D5110
// iblis: differs called here with the shared state in rcx; the tree declares it void()

struct Writer_00000001412D41A0
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual bool IsDeferred();          // 0x50
    Shared_00000001412D41A0* pShared;   // 0x08
};

// Appends the bytes to the shared buffer under its lock, then flushes unless deferred.
// 0x00000001412D41A0
int sub_00000001412D41A0(Writer_00000001412D41A0* pThis, const char* pData, unsigned long long nSize)
{
    Shared_00000001412D41A0* pShared = pThis->pShared;
    AcquireSRWLockExclusive(&pShared->lock);
    ByteVector_1400E84F0* pBuffer = &pShared->tBuffer;
    sub_0000000140208540(pBuffer, (unsigned char*)(pBuffer->pData + pBuffer->nSize), (const unsigned char*)pData, (const unsigned char*)(pData + nSize));
    ReleaseSRWLockExclusive(&pShared->lock);
    if (!pThis->IsDeferred())
        sub_00000001412D5110(pThis->pShared);
    return 0;
}
