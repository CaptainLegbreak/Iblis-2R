struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Buffer_140C0B260
{
    void* pData;
    unsigned long long nSize;
    long long nCapacity;
    void Free()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

struct Obj_140C0B260 { void* p0; Buffer_140C0B260 tBuffer; char pad20[0x108]; bool bReady; char pad129[7]; bool bOwned; void Release(); };

// 0x0000000140C0B260
void Obj_140C0B260::Release()
{
    if (bOwned)
    {
        bReady = false;
        tBuffer.Free();
    }
    bOwned = false;
}
