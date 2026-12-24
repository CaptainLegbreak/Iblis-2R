extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct Owner_14074B5D0;

// A stored callback: bit 0 of the first word set means it lives on the heap (pointer with the tag cleared),
// otherwise the callable object is the entry itself.
struct Callable_14074B5D0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(Owner_14074B5D0** ppOwner, int* pValue);
};

struct Entry_14074BEF0
{
    unsigned long long nTagged;             // 0x00
    unsigned char aUnknown08[0x48 - 0x08];
};

struct Array_14074BEF0
{
    Entry_14074BEF0* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
};

void sub_000000014074BEF0(Array_14074BEF0* pArray);   // 0x000000014074BEF0
void sub_000000014074BAA0(Array_14074BEF0* pDest, const Array_14074BEF0* pSource);   // 0x000000014074BAA0

struct LocalArray_14074B5D0
{
    Array_14074BEF0 tArray;                 // 0x00
    Entry_14074BEF0 aInline[4];             // 0x18
};

struct Owner_14074B5D0
{
    int nValue;                             // 0x00
    char pad04[0x20 - 0x04];
    void* tLock;                            // 0x20 (SRWLOCK)
    Array_14074BEF0 tCallbacks;             // 0x28
};

// Copies the owner's callbacks under its lock, then calls each one with the owner and its current value.
// 0x000000014074B5D0
void sub_000000014074B5D0(Owner_14074B5D0** ppOwner)
{
    Owner_14074B5D0* pOwner = *ppOwner;
    LocalArray_14074B5D0 tCopy;
    tCopy.tArray.pData = tCopy.aInline;
    tCopy.tArray.nCount = 0;
    tCopy.tArray.nCapacity = 0x8000000000000004ull;
    AcquireSRWLockExclusive(&pOwner->tLock);
    sub_000000014074BAA0(&tCopy.tArray, &(*ppOwner)->tCallbacks);
    ReleaseSRWLockExclusive(&pOwner->tLock);

    Entry_14074BEF0* pEntry = tCopy.tArray.pData;
    Entry_14074BEF0* pEnd = pEntry + tCopy.tArray.nCount;
    for (; pEntry != pEnd; ++pEntry)
    {
        int nValue = (*ppOwner)->nValue;
        Callable_14074B5D0* pCallable;
        if (*(unsigned char*)pEntry & 1)
            pCallable = (Callable_14074B5D0*)(pEntry->nTagged & ~1ull);
        else
            pCallable = (Callable_14074B5D0*)pEntry;
        pCallable->Invoke(ppOwner, &nValue);
    }
    sub_000000014074BEF0(&tCopy.tArray);
}
