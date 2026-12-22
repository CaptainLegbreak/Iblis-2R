inline void* operator new(unsigned long long, void* pPlace) noexcept
{
    return pPlace;
}
extern "C" long _InterlockedExchangeAdd(long volatile* pTarget, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Counted_140816000
{
    virtual ~Counted_140816000();
    virtual void DeleteThis();
    long volatile nRefs; // 0x08

    void Release()
    {
        if (_InterlockedExchangeAdd(&nRefs, -1) == 1)
            DeleteThis();
    }
};

struct Handle_140816000
{
    Counted_140816000* p;

    Handle_140816000()
        : p(nullptr)
    {
    }
    ~Handle_140816000()
    {
        if (p)
            p->Release();
    }
    void Clear()
    {
        Counted_140816000* pOld = p;
        if (pOld)
        {
            p = nullptr;
            pOld->Release();
        }
    }
};

struct Array_1407EA450
{
    Handle_140816000* pData; // 0x00
    unsigned int nSize;      // 0x08
    unsigned int nCapacity;  // 0x0C
};
bool sub_00000001407EA450(Array_1407EA450* pArray, unsigned int nCount); // 0x00000001407EA450

inline bool Reserve(Array_1407EA450* pArray, const unsigned int& nCount, unsigned long long nX)
{
    unsigned int nGrow;
    if (!pArray->nCapacity)
        nGrow = (unsigned int)nX;
    else if (nCount > pArray->nCapacity)
    {
        if (!nCount)
            nGrow = 8;
        else
        {
            nGrow = nCount + 8 + (nCount >> 1);
            if (nGrow < nCount)
                return false;
        }
    }
    else
        return true;
    return sub_00000001407EA450(pArray, nGrow);
}

inline void DestroyRange(Handle_140816000* pItems, int nFirst, int nEnd)
{
    Handle_140816000* pEnd = pItems + (unsigned int)nEnd;
    for (long long i = nFirst - nEnd; i < 0; i++)
        pEnd[i].~Handle_140816000();
}

inline bool Resize(Array_1407EA450* pArray, unsigned int nCount, const unsigned long long& nX)
{ unsigned long long v_nX = nX;
    const unsigned int& nNew = nCount;
    unsigned int nOld = pArray->nSize;
    if (nCount < nOld)
    {
        DestroyRange(pArray->pData, nCount, nOld);
    }
    else if (nCount > nOld)
    {
        if (!Reserve(pArray, nNew, v_nX))
            return false;
        long long nDelta = (int)(nOld - nCount);
        Handle_140816000* pEnd = pArray->pData + nCount;
        for (; nDelta < 0; ++nDelta)
            new (pEnd + nDelta) Handle_140816000();
    }
    pArray->nSize = nCount;
    return true;
}

struct IStream_140816000
{
    virtual void Slot0();
    virtual unsigned long long Read(void* pBuffer, unsigned long long nSize);
};

struct Loader_140816000
{
    bool sub_0000000140816000(IStream_140816000* pStream, Array_1407EA450* pArray);
};

// Reads a count and that many 32-bit ids into the array; each slot keeps its id where the pointer goes until the
// references are resolved.
// 0x0000000140816000
bool sub_0000000140816000(unsigned long long nX, IStream_140816000* pStream, Array_1407EA450* pArray)
{
    unsigned int& nCount = (unsigned int&)nX;
    if (pStream->Read(&nCount, 4) != 4 || nCount >= 0xFFFFFF)
        return false;
    if (!Resize(pArray, nCount, nX))
        return false;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        Handle_140816000* pItem = &pArray->pData[i];
        pItem->Clear();
        unsigned int nId;
        if (pStream->Read(&nId, 4) != 4)
            return false;
        *(unsigned int*)pItem = nId;
    }
    return true;
}
