// Copy-constructs an array of 0x10-byte reference-holding slots: copies the source's slots and adds a reference to
// each shared object.
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct Shared_140779710
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct Ref_140EE5560
{
    Shared_140779710* pShared;

    __forceinline Ref_140EE5560(const Ref_140EE5560& o) : pShared(o.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
};

struct Slot_140779710
{
    unsigned long long nKey;                // 0x00
    Ref_140EE5560 tShared;                  // 0x08

};

void sub_0000000140779710(Slot_140779710* pSlots, void* pUnused, int nCount);   // 0x0000000140779710

struct Array_1407A5400
{
    Slot_140779710* pData;                  // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    Array_1407A5400(const Array_1407A5400& o);
    void Assign(const Array_1407A5400& o);
};

bool sub_00000001407A5400(Array_1407A5400* pArray, unsigned int nCount);   // 0x00000001407A5400

inline void* operator new(unsigned long long, void* p) { return p; }

__forceinline void Array_1407A5400::Assign(const Array_1407A5400& o)
{
    const Slot_140779710* pSource = o.pData;
    unsigned int nSource = o.nCount;
    if (pSource == nullptr)
        return;
    sub_0000000140779710(pData, (void*)&o, nCount);
    nCount = 0;
    if (nSource == 0)
        return;
    if (nSource > nCapacity && !sub_00000001407A5400(this, nSource))
        return;
    Slot_140779710* pDest = pData;
    nCount = nSource;
    int k = 0;
    if (k < nSource)
    {
        int i = 0;
        do
        {
            const Slot_140779710& s = pSource[i];
        new (&pDest[i]) Slot_140779710(s);
            ++i;
        } while (i < nSource);
    }
}

// 0x0000000140EE5560
Array_1407A5400::Array_1407A5400(const Array_1407A5400& o) : pData(nullptr), nCount(0), nCapacity(0)
{
    Assign(o);
}
