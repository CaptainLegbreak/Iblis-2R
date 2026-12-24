typedef unsigned long long Size;
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Allocator_1408A9B80
{
    virtual void Slot0();
    virtual void* Alloc(Size nSize, Size nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141C1DCD0;   // 0x0000000141C1DCD0

inline Allocator_1408A9B80* GetAllocator_1408A9B80() { return reinterpret_cast<Allocator_1408A9B80*>(&g_0000000141C1DCD0); }

typedef unsigned long long Value_1408A9B80;

struct Vector_1408A9B80
{
    Value_1408A9B80* pData;                 // 0x00
    Size nSize;                             // 0x08
    Size nCapacity : 63;                    // 0x10
    Size bNotOwned : 1;                     // 0x10, set when the storage isn't the vector's own

    static __forceinline Value_1408A9B80* CopyRange(const Value_1408A9B80* pFirst, const Value_1408A9B80* pLast, Value_1408A9B80* pDest)
    {
        Size nCount = pLast - pFirst;
        memcpy(pDest, pFirst, nCount * sizeof(Value_1408A9B80));
        return pDest + nCount;
    }
    static __forceinline void ConstructRange(const Value_1408A9B80* pFirst, const Value_1408A9B80* pLast, Value_1408A9B80* pDest)
    {
        for (; pFirst != pLast; ++pFirst, ++pDest)
            *pDest = *pFirst;
    }
    static __forceinline Value_1408A9B80* Allocate(Size nCount)
    {
        Size nBytes = nCount * sizeof(Value_1408A9B80);
        if (!nBytes)
            return nullptr;
        return static_cast<Value_1408A9B80*>(GetAllocator_1408A9B80()->Alloc(nBytes, 8));
    }

    Vector_1408A9B80& operator=(const Vector_1408A9B80& tOther);
};

// Copy-assigns a vector of 8-byte values.
// 0x00000001408A9B80
Vector_1408A9B80& Vector_1408A9B80::operator=(const Vector_1408A9B80& tOther)
{
    if (this != &tOther)
    {
        if (tOther.nSize <= nSize)
        {
            CopyRange(tOther.pData, tOther.pData + tOther.nSize, pData);
            nSize = tOther.nSize;
        }
        else if (tOther.nSize <= nCapacity)
        {
            Value_1408A9B80* pEnd = CopyRange(tOther.pData, tOther.pData + nSize, pData);
            ConstructRange(tOther.pData + nSize, tOther.pData + tOther.nSize, pEnd);
            nSize = tOther.nSize;
        }
        else
        {
            if (!bNotOwned)
            {
                if (pData)
                    GetAllocator_1408A9B80()->Free(pData);
                pData = nullptr;
            }
            Value_1408A9B80* pNew = Allocate(tOther.nSize);
            ConstructRange(tOther.pData, tOther.pData + tOther.nSize, pNew);
            nSize = tOther.nSize;
            nCapacity = tOther.nSize;
            bNotOwned = 0;
            pData = pNew;
        }
    }
    return *this;
}
