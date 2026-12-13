struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct Visitor
{
    virtual void Slot0();
    virtual void Visit(void* pFirst, void* pSecond);
};

struct Holder
{
    void* pVtable;
    char aData8[0x38];
    char aData40[0x98];
    _RTL_SRWLOCK lock;

    void Accept(Visitor* pVisitor);
};

// 0x00000001414FBA80
void Holder::Accept(Visitor* pVisitor)
{
    AcquireSRWLockExclusive(&lock);
    pVisitor->Visit(aData40, aData8);
    ReleaseSRWLockExclusive(&lock);
}
