extern "C" void __stosb(unsigned char* pDest, unsigned char nData, unsigned long long nCount);
#pragma intrinsic(__stosb)

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

void sub_00000001414E8158(void* pBlock);   // 0x00000001414E8158
// iblis: differs the callee frees the block passed in rcx (the call site loads it), so it takes a pointer

// A byte buffer that wipes its storage to zero before freeing it.
struct SecureBuffer_1413B29E0
{
    unsigned char* pBegin;                  // 0x00
    unsigned char* pEnd;                    // 0x08
    unsigned char* pCapacityEnd;            // 0x10

    ~SecureBuffer_1413B29E0()
    {
        unsigned char* pData = pBegin;
        if (pData)
        {
            __stosb(pData, 0, pCapacityEnd - pData);
            sub_00000001414E8158(pData);
            pBegin = 0;
            pEnd = 0;
            pCapacityEnd = 0;
        }
    }
};

struct Object_1413B29E0
{
    void* p00;                              // 0x00
    SecureBuffer_1413B29E0 tBuffer;         // 0x08
};

// Scalar deleting destructor (compiler-made in the original): wipes the buffer to zero before freeing it, clears the
// three pointers, then gives the object back to the default allocator when bit 0 of the flags is set.
// 0x00000001413B29E0
Object_1413B29E0* sub_00000001413B29E0(Object_1413B29E0* pObject, unsigned int nFlags)
{
    pObject->tBuffer.~SecureBuffer_1413B29E0();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
