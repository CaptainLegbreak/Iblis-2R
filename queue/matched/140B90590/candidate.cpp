struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60(); // 0x0000000140B3AC60

struct Buffer_140B90590
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;
    void Free()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

struct Obj_140B90590 { void* p0; Buffer_140B90590 tBuffer; char pad20[0x108]; bool bReady; char pad129[7]; bool bOwned; void Release(); };

// 0x0000000140B90590
void Obj_140B90590::Release()
{
    if (bOwned)
    {
        bReady = false;
        tBuffer.Free();
    }
    bOwned = false;
}
