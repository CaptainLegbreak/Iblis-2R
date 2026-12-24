// Move constructor of an array of wide strings: takes over owned storage outright;
// storage the source does not own is copied element by element, moving each string.

struct IAllocator_415AEB00;
typedef void* (*AllocFn_14147E990)(IAllocator_415AEB00* pAllocator, unsigned long long nSize, unsigned long long nAlign);
struct AllocatorVtbl_14147E990 { void* pSlot0; AllocFn_14147E990 pfnAlloc; };
struct IAllocator_415AEB00 { AllocatorVtbl_14147E990* pVtbl; };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct WideString_14147E990;
void sub_00000001409B9FE0(WideString_14147E990* pThis, const wchar_t* pText, unsigned long long nLength);   // 0x00000001409B9FE0

struct WideString_14147E990
{
    wchar_t* pData;                             // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    wchar_t aBuffer[16];                        // 0x18

    __forceinline void MoveFrom(WideString_14147E990& other)
    {
        wchar_t* pText = other.pData;
        if (!other.bNotOwned)
        {
            bNotOwned = 0;
            pData = pText;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            other.pData = other.aBuffer;
            other.nSize = 0;
            other.nCapacity = 15;
            other.bNotOwned = 1;
            other.pData[0] = 0;
        }
        else
        {
            sub_00000001409B9FE0(this, pText, other.nSize);
        }
    }
};

struct WideStringArray_14147E990
{
    WideString_14147E990* pData;                // 0x00
    unsigned long long nCount;                  // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    WideStringArray_14147E990(WideStringArray_14147E990&& other);

    __forceinline long long MoveRange(WideString_14147E990* pBegin, WideString_14147E990* pEnd)
    {
        long long n = pEnd - pBegin;
        IAllocator_415AEB00* pAllocator = sub_0000000140B3AC60();
        AllocFn_14147E990 pfnAlloc = pAllocator->pVtbl->pfnAlloc;
        WideString_14147E990* pOut = (WideString_14147E990*)pfnAlloc(pAllocator, n * sizeof(WideString_14147E990), 0x10);
        pData = pOut;
        nCapacity = n;
        bNotOwned = 0;
        for (; pBegin != pEnd; ++pBegin, ++pOut)
            pOut->MoveFrom(*pBegin);
        return n;
    }
};

// 0x000000014147E990
WideStringArray_14147E990::WideStringArray_14147E990(WideStringArray_14147E990&& other)
{
    pData = 0;
    nCount = 0;
    nCapacity = 0;
    bNotOwned = 0;
    WideString_14147E990* pBegin = other.pData;
    if (!other.bNotOwned)
    {
        pData = pBegin;
        nCount = other.nCount;
        nCapacity = other.nCapacity;
        other.nCapacity = 0;
        other.pData = 0;
        other.nCount = 0;
    }
    else
    {
        nCount = MoveRange(pBegin, pBegin + other.nCount);
    }
}
