extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct TripleArray_140775090;
bool sub_0000000140775090(TripleArray_140775090* pArray, unsigned int nCount);   // 0x0000000140775090
// iblis: differs this unit's own view of the types; same registers and sizes

extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct Counted_140EF2AA0
{
    void* pVtbl;                            // 0x00
    long volatile nRefs;                    // 0x08
};
struct Ref_140EF2AA0
{
    Counted_140EF2AA0* pObject;             // 0x00

    Ref_140EF2AA0(const Ref_140EF2AA0& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->nRefs);
    }
};

struct Array_140EF2AA0
{
    Ref_140EF2AA0* pData;                   // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    __forceinline void Assign(const Ref_140EF2AA0* pFrom, unsigned int nNew)
    {
        auto v0_r = nNew; auto& v0_ = v0_r;
        if (pFrom && v0_)
        {
            if (!sub_0000000140775090((TripleArray_140775090*)this, v0_))
                return;
            Ref_140EF2AA0* pTo = pData;
            nCount = nNew;
            unsigned long long n = nNew;
            unsigned long long i = 0;
            do
            {
                new (&pTo[i]) Ref_140EF2AA0(pFrom[i]);
                ++i;
            } while (--n);
        } if (pFrom) { _ReadWriteBarrier(); }
    }

    Array_140EF2AA0(const Array_140EF2AA0& tOther) : pData(nullptr), nCount(0), nCapacity(0)
    {
        struct { const Ref_140EF2AA0* p; unsigned int n; } tFrom = {tOther.pData, tOther.nCount};
        Assign(tFrom.p, tFrom.n);
    }
};

struct Record_140EF2AA0
{
    int nId;                                // 0x00
    Array_140EF2AA0 tRefs;                  // 0x08

    Record_140EF2AA0(const Record_140EF2AA0& tOther);
};

// Copies the id and takes a reference on each object of the other record's list.
// 0x0000000140EF2AA0
Record_140EF2AA0::Record_140EF2AA0(const Record_140EF2AA0& tOther) : nId(tOther.nId), tRefs(tOther.tRefs)
{
}
