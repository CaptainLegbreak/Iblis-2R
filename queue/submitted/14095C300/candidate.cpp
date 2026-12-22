
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
template<class T> __forceinline T LoadB(const T& r) { _ReadWriteBarrier(); const T n = r; _ReadWriteBarrier(); return n; }
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
#pragma intrinsic(_InterlockedExchangeAdd)

struct Shared_14095C300
{
    long volatile nRefCount;                    // 0x00
    unsigned char nType;                        // 0x04
};

void sub_000000014084CCB0(void* pObject);   // 0x000000014084CCB0

// A counted reference; 0x14084CCB0 drops one reference.
struct Ref_14095C300
{
    Shared_14095C300* pShared;

    Ref_14095C300(const Ref_14095C300& other) : pShared(other.pShared)
    {
        if (pShared)
            _InterlockedExchangeAdd(&pShared->nRefCount, 1);
    }

    ~Ref_14095C300()
    {
        if (pShared)
            sub_000000014084CCB0(pShared);
    }

    Ref_14095C300& operator=(const Ref_14095C300& other)
    {
        Shared_14095C300* pNew = other.pShared;
        if (pNew != pShared)
        {
            if (pShared)
                sub_000000014084CCB0(pShared);
            pShared = pNew;
            if (pNew)
                _InterlockedExchangeAdd(&pNew->nRefCount, 1);
        }
        return *this;
    }

    void Reset()
    {
        if (pShared)
            sub_000000014084CCB0(pShared);
        pShared = nullptr;
    }
};

extern Ref_14095C300 g_0000000141E4F6C8;   // 0x0000000141E4F6C8

// Keeps the given object as the current one, or clears the current one when the object is of type 4.
// 0x000000014095C300
void sub_000000014095C300(Ref_14095C300 tRef)
{
    if (LoadB(tRef.pShared->nType) != 4)
        g_0000000141E4F6C8 = tRef;
    else
        g_0000000141E4F6C8.Reset();
}
