typedef unsigned long long Size;
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct Allocator_14091B190
{
    virtual void Slot0();
    virtual void* Alloc(Size nSize, Size nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
extern void** g_0000000141D0CEA0;   // 0x0000000141D0CEA0

inline Allocator_14091B190* GetAllocator_14091B190() { return reinterpret_cast<Allocator_14091B190*>(&g_0000000141D0CEA0); }

typedef unsigned long long Value_14091B190;

struct Vector_14091B190
{
    Value_14091B190* pData;                 // 0x00
    Size nSize;                             // 0x08
    Size nCapacity : 63;                    // 0x10
    Size bNotOwned : 1;                     // 0x10, set when the storage isn't the vector's own

    static __forceinline Value_14091B190* CopyRange(const Value_14091B190* pFirst, const Value_14091B190* pLast, Value_14091B190* pDest)
    {
        Size nCount = pLast - pFirst;
        memcpy(pDest, pFirst, nCount * sizeof(Value_14091B190));
        return pDest + nCount;
    }
    static __forceinline void ConstructRange(const Value_14091B190* pFirst, const Value_14091B190* pLast, Value_14091B190* pDest)
    {
        for (; pFirst != pLast; ++pFirst, ++pDest)
            *pDest = *pFirst;
    }
    static __forceinline Value_14091B190* Allocate(Size nCount)
    {
        Size nBytes = nCount * sizeof(Value_14091B190);
        if (!nBytes)
            return nullptr;
        return static_cast<Value_14091B190*>(GetAllocator_14091B190()->Alloc(nBytes, 8));
    }

    Vector_14091B190& operator=(const Vector_14091B190& tOther);
};

// Copy-assigns a vector of 8-byte values.
// 0x000000014091B190
Vector_14091B190& Vector_14091B190::operator=(const Vector_14091B190& tOther)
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
            Value_14091B190* pEnd = CopyRange(tOther.pData, tOther.pData + nSize, pData);
            ConstructRange(tOther.pData + nSize, tOther.pData + tOther.nSize, pEnd);
            nSize = tOther.nSize;
        }
        else
        {
            if (!bNotOwned)
            {
                if (pData)
                    GetAllocator_14091B190()->Free(pData);
                pData = nullptr;
            }
            Value_14091B190* pNew = Allocate(tOther.nSize);
            ConstructRange(tOther.pData, tOther.pData + tOther.nSize, pNew);
            nSize = tOther.nSize;
            nCapacity = tOther.nSize;
            bNotOwned = 0;
            pData = pNew;
        }
    }
    return *this;
}
