struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Buffer_140B90590
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;
};

struct Obj_140B90590 { void* p0; Buffer_140B90590 tBuffer; char pad20[0x108]; bool bReady; char pad129[7]; bool bOwned; char pad131[7];
    void Release();   // 0x0000000140b90590
};

struct Array_140B8FF80
{
    Obj_140B90590* pData;                    // 0x00
    unsigned long long nCount;     // 0x08
    long long nCapacity;           // 0x10, negative: storage not owned
};

// Releases an array of 0x138-byte elements: destroys each one, then frees the storage when the array owns it.
// 0x0000000140B8FF80
void sub_0000000140B8FF80(Array_140B8FF80* pArray)
{
    for (Obj_140B90590* p = pArray->pData, *pEnd = pArray->pData + pArray->nCount; p != pEnd; ++p)
        p->Release();
    if (pArray->nCapacity >= 0)
    {
        void* pMemory = pArray->pData;
        sub_0000000140B3AC60()->Free(pMemory);
        pArray->pData = nullptr;
    }
}
