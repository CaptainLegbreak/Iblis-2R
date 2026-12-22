// Copy-constructs an array of 0x10-byte reference-holding slots: copies the source's slots and adds a reference to
// each shared object.
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedIncrement)

struct Shared_1407EA830
{
    virtual void Destroy(int nFlags);
    volatile long nRefs;                    // 0x08
};

struct Ref_140F69890
{
    Shared_1407EA830* pShared;

    __forceinline Ref_140F69890(const Ref_140F69890& o) : pShared(o.pShared)
    {
        if (pShared)
            _InterlockedIncrement(&pShared->nRefs);
    }
};

struct Slot_1407EA830
{
    unsigned long long nKey;                // 0x00
    Ref_140F69890 tShared;                  // 0x08

};

void sub_00000001407EA830(Slot_1407EA830* pSlots, void* pUnused, int nCount);   // 0x00000001407EA830

struct Array_140816520
{
    Slot_1407EA830* pData;                  // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    Array_140816520(const Array_140816520& o);
    void Assign(const Array_140816520& o);
};

bool sub_0000000140816520(Array_140816520* pArray, unsigned int nCount);   // 0x0000000140816520

inline void* operator new(unsigned long long, void* p) { return p; }

__forceinline void Array_140816520::Assign(const Array_140816520& o)
{
    const Slot_1407EA830* pSource = o.pData;
    unsigned int nSource = o.nCount;
    if (pSource == nullptr)
        return;
    sub_00000001407EA830(pData, (void*)&o, nCount);
    nCount = 0;
    if (nSource == 0)
        return;
    if (nSource > nCapacity && !sub_0000000140816520(this, nSource))
        return;
    Slot_1407EA830* pDest = pData;
    nCount = nSource;
    int k = 0;
    if (k < nSource)
    {
        int i = 0;
        do
        {
            const Slot_1407EA830& s = pSource[i];
        new (&pDest[i]) Slot_1407EA830(s);
            ++i;
        } while (i < nSource);
    }
}

// 0x0000000140F69890
Array_140816520::Array_140816520(const Array_140816520& o) : pData(nullptr), nCount(0), nCapacity(0)
{
    Assign(o);
}
