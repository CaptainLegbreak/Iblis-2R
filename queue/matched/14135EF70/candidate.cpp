struct _RTL_SRWLOCK
{
    void* Ptr;
};
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct ByteVector_140104BA0 { char* pData; unsigned long long nSize; };
unsigned char* sub_000000014024D890(ByteVector_140104BA0* pVector, unsigned char* pWhere, const unsigned char* pFirst, const unsigned char* pLast);   // 0x000000014024D890

struct Shared_000000014135EF70
{
    char _pad00[0x30];
    ByteVector_140104BA0 tBuffer;   // 0x30
    char _pad40[0x20];
    _RTL_SRWLOCK lock;                 // 0x60
};

void sub_000000014135FE90(Shared_000000014135EF70* pShared);   // 0x000000014135FE90
// iblis: differs called here with the shared state in rcx; the tree declares it void()

struct Writer_000000014135EF70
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
    Shared_000000014135EF70* pShared;   // 0x08
};

// Appends the bytes to the shared buffer under its lock, then flushes unless deferred.
// 0x000000014135EF70
int sub_000000014135EF70(Writer_000000014135EF70* pThis, const char* pData, unsigned long long nSize)
{
    Shared_000000014135EF70* pShared = pThis->pShared;
    AcquireSRWLockExclusive(&pShared->lock);
    ByteVector_140104BA0* pBuffer = &pShared->tBuffer;
    sub_000000014024D890(pBuffer, (unsigned char*)(pBuffer->pData + pBuffer->nSize), (const unsigned char*)pData, (const unsigned char*)(pData + nSize));
    ReleaseSRWLockExclusive(&pShared->lock);
    if (!pThis->IsDeferred())
        sub_000000014135FE90(pThis->pShared);
    return 0;
}
