extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(void* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(void* pLock);

struct Owner_1407BB3F0;

// A stored callback: bit 0 of the first word set means it lives on the heap (pointer with the tag cleared),
// otherwise the callable object is the entry itself.
struct Callable_1407BB3F0
{
    virtual void Destroy(int nFlags);
    virtual void Invoke(Owner_1407BB3F0** ppOwner, int* pValue);
};

struct Entry_1407BBD10
{
    unsigned long long nTagged;             // 0x00
    unsigned char aUnknown08[0x48 - 0x08];
};

struct Array_1407BBD10
{
    Entry_1407BBD10* pData;                 // 0x00
    unsigned long long nCount;              // 0x08
    long long nCapacity;                    // 0x10
};

void sub_00000001407BBD10(Array_1407BBD10* pArray);   // 0x00000001407BBD10
void sub_00000001407BB8C0(Array_1407BBD10* pDest, const Array_1407BBD10* pSource);   // 0x00000001407BB8C0

struct LocalArray_1407BB3F0
{
    Array_1407BBD10 tArray;                 // 0x00
    Entry_1407BBD10 aInline[4];             // 0x18
};

struct Owner_1407BB3F0
{
    int nValue;                             // 0x00
    char pad04[0x20 - 0x04];
    void* tLock;                            // 0x20 (SRWLOCK)
    Array_1407BBD10 tCallbacks;             // 0x28
};

// Copies the owner's callbacks under its lock, then calls each one with the owner and its current value.
// 0x00000001407BB3F0
void sub_00000001407BB3F0(Owner_1407BB3F0** ppOwner)
{
    Owner_1407BB3F0* pOwner = *ppOwner;
    LocalArray_1407BB3F0 tCopy;
    tCopy.tArray.pData = tCopy.aInline;
    tCopy.tArray.nCount = 0;
    tCopy.tArray.nCapacity = 0x8000000000000004ull;
    AcquireSRWLockExclusive(&pOwner->tLock);
    sub_00000001407BB8C0(&tCopy.tArray, &(*ppOwner)->tCallbacks);
    ReleaseSRWLockExclusive(&pOwner->tLock);

    Entry_1407BBD10* pEntry = tCopy.tArray.pData;
    Entry_1407BBD10* pEnd = pEntry + tCopy.tArray.nCount;
    for (; pEntry != pEnd; ++pEntry)
    {
        int nValue = (*ppOwner)->nValue;
        Callable_1407BB3F0* pCallable;
        if (*(unsigned char*)pEntry & 1)
            pCallable = (Callable_1407BB3F0*)(pEntry->nTagged & ~1ull);
        else
            pCallable = (Callable_1407BB3F0*)pEntry;
        pCallable->Invoke(ppOwner, &nValue);
    }
    sub_00000001407BBD10(&tCopy.tArray);
}
