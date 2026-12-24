struct IAllocator_415AEB00 { virtual void Slot0(); virtual void Slot1(); virtual void Slot2(); virtual void Slot3(); virtual void Free(void* pMemory); };
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Buffer1402EAA90
{
    void* pData;
    long long nSize;
    long long nCapacity;
};

// Destroys a range of buffers: each owned one (capacity not negative) is freed and its data pointer cleared.
// 0x00000001402EAA90
void sub_00000001402EAA90(Buffer1402EAA90* pFirst, Buffer1402EAA90* pLast)
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->nCapacity >= 0)
        {
            void* pData = pFirst->pData;
            sub_0000000140B3AC60()->Free(pData);
            pFirst->pData = 0;
        }
    }
}
