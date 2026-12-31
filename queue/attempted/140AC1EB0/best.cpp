// iblis: eh:sc
// Scalar deleting destructor: frees every pointer the list at +0x78 holds through the object's allocator, destroys the
// list and the owned buffer at +0x60, then the base (its three lists), and frees the object when asked.
extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_0000000141E3F448;   // 0x0000000141E3F448
extern IAllocator* g_0000000141E3F510;   // 0x0000000141E3F510

inline IAllocator* GetAllocator()
{
    if (!g_0000000141E3F510)
    {
        g_0000000141E3F448.pVtbl = g_000000014169B820;
        _ReadWriteBarrier();
        g_0000000141E3F510 = reinterpret_cast<IAllocator*>(&g_0000000141E3F448);
    }
    return g_0000000141E3F510;
}

// An array of pointers with its allocator.
struct Array_140AA13F0
{
    IAllocator* pAllocator;                 // 0x00
    void** pData;                           // 0x08
    unsigned int nCount;                    // 0x10
    unsigned int n14;

    void** begin() { return pData; }
    void** end() { return pData + nCount; }
    inline void Destroy();
    void FreeAll(IAllocator*& pOwner)
    {
        for (void **p = pData, **pEnd = p + nCount; p != pEnd; ++p)
            pOwner->Free(*p);
    }
    void Free() { pAllocator->Free(pData); }
};
void sub_0000000140AA13F0(Array_140AA13F0* pArray);   // 0x0000000140AA13F0
inline void Array_140AA13F0::Destroy() { sub_0000000140AA13F0(this); }

extern const char g_0000000141689280[];   // 0x0000000141689280
extern const char g_000000014168ADF0[];   // 0x000000014168ADF0

struct Base_140AC1EB0
{
    const void* pVtbl;                      // 0x00
    IAllocator* pAllocator;                 // 0x08
    Array_140AA13F0 aFirst;                 // 0x10
    Array_140AA13F0 aSecond;                // 0x28
    Array_140AA13F0 aThird;                 // 0x40

    // ~Base_140AC1EB0
    ~Base_140AC1EB0() noexcept
    {
        pVtbl = g_0000000141689280;
        sub_0000000140AA13F0(&aThird);
        sub_0000000140AA13F0(&aSecond);
        sub_0000000140AA13F0(&aFirst);
    }
};

struct Object_140AC1EB0
{
    const void* pVtbl;                      // 0x00
    IAllocator* pAllocator;                 // 0x08
    char pad10[0x48];
    char pad58[8];
    Array_140AA13F0 aBuffer;                // 0x60
    Array_140AA13F0 aList;                  // 0x78

    void FreeAll(Array_140AA13F0& list)
    {
        for (void **p = list.pData, **pEnd = p + list.nCount; p != pEnd; ++p)
            pAllocator->Free(*p);
    }
    // ~Object_140AC1EB0
    void Destroy() 
    {
        pVtbl = g_000000014168ADF0;
        Array_140AA13F0& list = aList;
        for (void **p = list.pData, **pEnd = p + list.nCount; p != pEnd; ++p)
            pAllocator->Free(*p);
        sub_0000000140AA13F0(&aList);
        aBuffer.Free();
        reinterpret_cast<Base_140AC1EB0*>(this)->~Base_140AC1EB0();
    }
};

// 0x0000000140AC1EB0
Object_140AC1EB0* sub_0000000140AC1EB0(Object_140AC1EB0* pObject, unsigned int nFlags)
{
    pObject->Destroy();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
