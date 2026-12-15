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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

void sub_000000014157AA04(void* pBlock);   // 0x000000014157AA04
// iblis: differs the callee frees the block passed in rcx (the call site loads it), so it takes a pointer

// A byte buffer that wipes its storage to zero before freeing it.
struct SecureBuffer_141441020
{
    unsigned char* pBegin;                  // 0x00
    unsigned char* pEnd;                    // 0x08
    unsigned char* pCapacityEnd;            // 0x10

    ~SecureBuffer_141441020()
    {
        unsigned char* pData = pBegin;
        if (pData)
        {
            __stosb(pData, 0, pCapacityEnd - pData);
            sub_000000014157AA04(pData);
            pBegin = 0;
            pEnd = 0;
            pCapacityEnd = 0;
        }
    }
};

struct Object_141441020
{
    void* p00;                              // 0x00
    SecureBuffer_141441020 tBuffer;         // 0x08
};

// Scalar deleting destructor (compiler-made in the original): wipes the buffer to zero before freeing it, clears the
// three pointers, then gives the object back to the default allocator when bit 0 of the flags is set.
// 0x0000000141441020
Object_141441020* sub_0000000141441020(Object_141441020* pObject, unsigned int nFlags)
{
    pObject->tBuffer.~SecureBuffer_141441020();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pObject)
            pAllocator->Free(pObject);
    }
    return pObject;
}
