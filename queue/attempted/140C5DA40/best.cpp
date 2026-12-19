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
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Buffer_140C5DA40
{
    void* pData;               // 0x00
    long long nSize;           // 0x08
    long long nCapacity;       // 0x10 (negative: the buffer is not owned)

    ~Buffer_140C5DA40()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    static void operator delete(void* pMemory)
    {
        GetAllocator()->Free(pMemory);
    }
};

struct Value_140C5DA40
{
    unsigned char pad00[0x18];
    void* pValue;              // 0x18
    int nType;                 // 0x20
};

inline void Clear_140C5DA40(Value_140C5DA40* pThis)
{
    int nType = pThis->nType;
    if (nType == 4 || nType == 5)
    {
        Buffer_140C5DA40* pBuffer = static_cast<Buffer_140C5DA40*>(pThis->pValue);
        if (pBuffer != nullptr)
        {
            pBuffer->~Buffer_140C5DA40();
            Buffer_140C5DA40::operator delete(pBuffer);
        }
    }
}

// Sets the value to a plain pointer (type 2), deleting the owned buffer first when the old type was 4 or 5.
// 0x0000000140C5DA40
void sub_0000000140C5DA40(Value_140C5DA40* pThis, void* pValue)
{
    if (pThis->nType != 2)
    {
        Clear_140C5DA40(pThis);
        pThis->nType = 2;
    }
    pThis->pValue = pValue;
}
