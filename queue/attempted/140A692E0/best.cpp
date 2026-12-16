extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct IAllocator_140A692E0
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator_140A692E0
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator_140A692E0 g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator_140A692E0* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator_140A692E0* GetAllocator_140A692E0()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator_140A692E0*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct AllocTag_140A692E0 {};

static const int g_000000014165C33C = 4;   // 0x000000014165C33C

inline void* operator new[](unsigned long long nSize, AllocTag_140A692E0)
{
    IAllocator_140A692E0* pAllocator = GetAllocator_140A692E0();
    if (nSize == 0)
        nSize = 1;
    return pAllocator->Alloc(nSize, 0x10);
}

template <class T> inline const T& Max_140A692E0(const T& tLeft, const T& tRight)
{
    return tLeft < tRight ? tRight : tLeft;
}

template <class T> inline const T& MaxB_140A692E0(const T& tLeft, const T& tRight)
{
    return tRight < tLeft ? tLeft : tRight;
}

template <class T> inline const T& MaxC_140A692E0(const T& tLeft, const T& tRight)
{
    return tLeft >= tRight ? tLeft : tRight;
}

template <class T> inline const T& MaxD_140A692E0(const T& tLeft, const T& tRight)
{
    return tLeft > tRight ? tLeft : tRight;
}

// A growable array of 8-byte entries.
struct Array_140A692E0
{

    long long* pData;           // 0x00
    int nUnknown08;             // 0x08
    int nCount;                 // 0x0C
    int nCapacity;              // 0x10

    void Reserve(int nMinimum);
};

// Grows the storage to at least the given capacity (doubling, and never below the minimum size), keeping the entries.
// 0x0000000140A692E0
void Array_140A692E0::Reserve(int nMinimum)
{
    if (nCapacity >= nMinimum)
        return;
    long long* pOld = pData;
    int nDouble = nCapacity * 2;
    nCapacity = MaxC_140A692E0(g_000000014165C33C, MaxC_140A692E0(nDouble, nMinimum));
    AllocTag_140A692E0 tTag;
    pData = new (tTag) long long[nCapacity];
    if (pOld)
    {
        memcpy(pData, pOld, nCount * sizeof(long long));
        GetAllocator_140A692E0()->Free(pOld);
    }
}
