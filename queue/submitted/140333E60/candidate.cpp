struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Buffer140333E60
{
    void* pData;
    long long nSize;
    long long nCapacity;
};

// Destroys a range of buffers: each owned one (capacity not negative) is freed and its data pointer cleared.
// 0x0000000140333E60
void sub_0000000140333E60(Buffer140333E60* pFirst, Buffer140333E60* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->nCapacity >= 0)
        {
            void* pData = pFirst->pData;
            sub_0000000140BB4BD0()->Free(pData);
            pFirst->pData = 0;
        }
    }
}
