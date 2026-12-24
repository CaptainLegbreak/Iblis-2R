struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct Shared_00000001405CFB20;
void Release(Shared_00000001405CFB20* pShared);   // 0x00000001405D3480
// iblis: differs its body reads the shared object from rcx (mov r14, rcx), so it takes it as a parameter; the other units only forward to it with no arguments

extern const void* const g_0000000141576DD0;   // 0x0000000141576DD0

// A handle to a shared job: a vtable and a counted reference.
struct Ref_140510160
{
    Shared_00000001405CFB20* pShared;           // 0x00

    void Reset()
    {
        if (pShared)
            Release(pShared);
        pShared = nullptr;
    }
};

struct Handle_140510160
{
    const void* pVtbl;                          // 0x00
    Ref_140510160 tRef;                         // 0x08

    void Destroy()
    {
        pVtbl = g_0000000141576DD0;
        tRef.Reset();
    }
};

// An array of handles; a negative capacity marks storage it does not own.
struct HandleArray_140510160
{
    Handle_140510160* pData;                    // 0x00
    unsigned long long nCount;                  // 0x08
    long long nCapacity;                        // 0x10
};

// Destroys every handle, then frees the storage when the array owns it.
// 0x0000000140510160
void sub_0000000140510160(HandleArray_140510160* pArray)
{
    for (Handle_140510160* pHandle = pArray->pData, *pEnd = pArray->pData + pArray->nCount; pHandle != pEnd; ++pHandle)
        pHandle->Destroy();

    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
