// iblis: eh:sc
// Lets go of the three strings of a file stream.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Reset(void* pMemory);
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0() noexcept;   // 0x0000000140BB4BD0
extern const char g_0000000141776A88[];   // 0x0000000141776A88
struct Buffer_140B23EB0
{
    void* pData;
    unsigned long long nCount;
    long long nCapacity;   // negative: storage not owned
    char aInline[0x10];

    void Release()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct Object_140B23EB0
{
    const void* pVtbl;                      // 0x00
    Buffer_140B23EB0 tFirst;              // 0x08
    Buffer_140B23EB0 tSecond;             // 0x30
    char unk0x58[0x18];
    Buffer_140B23EB0 tThird;              // 0x70
};

// 0x0000000140B23EB0
void sub_0000000140B23EB0(Object_140B23EB0* pObject) noexcept
{
    pObject->pVtbl = g_0000000141776A88;
    if (pObject->tThird.nCapacity >= 0)
    {
        void* pMemory = pObject->tThird.pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pObject->tThird.pData = nullptr;
    }
    pObject->tSecond.Release();
    pObject->tFirst.Release();
}
