
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
template<class T> __forceinline T LoadB(const T& r) { _ReadWriteBarrier(); const T n = r; _ReadWriteBarrier(); return n; }
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_1408E95D0
{
    long volatile nRefCount;                    // 0x00
    unsigned char nType;                        // 0x04
};

void sub_00000001407DBB70(void* pObject);   // 0x00000001407DBB70

// A counted reference; 0x1407DBB70 drops one reference.
struct Ref_1408E95D0
{
    Shared_1408E95D0* pShared;

    Ref_1408E95D0(const Ref_1408E95D0& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }

    ~Ref_1408E95D0()
    {
        if (pShared)
            sub_00000001407DBB70(pShared);
    }

    Ref_1408E95D0& operator=(const Ref_1408E95D0& other)
    {
        Shared_1408E95D0* pNew = other.pShared;
        if (pNew != pShared)
        {
            if (pShared)
                sub_00000001407DBB70(pShared);
            pShared = pNew;
            if (pNew)
                _InterlockedExchangeAdd(&pNew->nRefCount, 1);
        }
        return *this;
    }

    void Reset()
    {
        if (pShared)
            sub_00000001407DBB70(pShared);
        pShared = nullptr;
    }
};

extern Ref_1408E95D0 g_0000000141D60418;   // 0x0000000141D60418

// Keeps the given object as the current one, or clears the current one when the object is of type 4.
// 0x00000001408E95D0
void sub_00000001408E95D0(Ref_1408E95D0 tRef)
{
    if (LoadB(tRef.pShared->nType) != 4)
        g_0000000141D60418 = tRef;
    else
        g_0000000141D60418.Reset();
}
