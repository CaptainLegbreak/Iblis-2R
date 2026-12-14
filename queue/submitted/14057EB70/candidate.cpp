struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct Shared_000000014063F490;
void sub_0000000140642DF0(Shared_000000014063F490* pShared);   // 0x0000000140642DF0
// iblis: differs its body reads the shared object from rcx (mov r14, rcx), so it takes it as a parameter; the other units only forward to it with no arguments

extern const void* const g_0000000141658B80;   // 0x0000000141658B80

// A handle to a shared job: a vtable and a counted reference.
struct Ref_14057EB70
{
    Shared_000000014063F490* pShared;           // 0x00

    void Reset()
    {
        if (pShared)
            sub_0000000140642DF0(pShared);
        pShared = nullptr;
    }
};

struct Handle_14057EB70
{
    const void* pVtbl;                          // 0x00
    Ref_14057EB70 tRef;                         // 0x08

    void Destroy()
    {
        pVtbl = g_0000000141658B80;
        tRef.Reset();
    }
};

// An array of handles; a negative capacity marks storage it does not own.
struct HandleArray_14057EB70
{
    Handle_14057EB70* pData;                    // 0x00
    unsigned long long nCount;                  // 0x08
    long long nCapacity;                        // 0x10
};

// Destroys every handle, then frees the storage when the array owns it.
// 0x000000014057EB70
void sub_000000014057EB70(HandleArray_14057EB70* pArray)
{
    for (Handle_14057EB70* pHandle = pArray->pData, *pEnd = pArray->pData + pArray->nCount; pHandle != pEnd; ++pHandle)
        pHandle->Destroy();

    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140BB4BD0()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
