struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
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

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

struct Buffer_140954CC0
{
    void* pData;                  // 0x00
    long long nCount;             // 0x08
    long long nCapacity;          // 0x10 (negative when the storage is not owned)

    ~Buffer_140954CC0()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

void sub_000000014090D6F0(void* pMember);   // 0x000000014090D6F0
// iblis: differs takes the member it releases in rcx; the starter stubs elsewhere declare it with no parameters

struct Member_140954CC0
{
    void* pValue;
    ~Member_140954CC0()
    {
        if (pValue)
            sub_000000014090D6F0(pValue);
    }
};

struct Object_140954CC0
{
    char unk0x00[0x08];
    Buffer_140954CC0 tBuffer;     // 0x08
    char unk0x20[0xC0 - 0x20];
    Member_140954CC0 tMember;     // 0xC0
};

// Scalar deleting destructor (compiler-made in the original): releases the member at +0xC0 and the buffer, then
// frees the object when asked to.
// 0x0000000140954CC0
Object_140954CC0* sub_0000000140954CC0(Object_140954CC0* pThis, unsigned int nFlags)
{
    pThis->tMember.~Member_140954CC0();
    pThis->tBuffer.~Buffer_140954CC0();
    if (nFlags & 1)
    {
        IAllocator* pAllocator = GetAllocator();
        if (pThis)
            pAllocator->Free(pThis);
    }
    return pThis;
}
