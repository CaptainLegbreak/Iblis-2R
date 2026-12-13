struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

void sub_000000014094EC60(void* pHandle);   // 0x000000014094EC60
// iblis: differs the handle is passed in rcx

struct Object_1405B6F60
{
    void* pData;                    // 0x00
    char aUnk08[0x8];
    long long nCapacity;            // 0x10 (negative: storage not owned)
    char aUnk18[0xC0 - 0x18];
    void* pHandle;                  // 0xC0
};

// Destroys a range of objects: releases each one's handle, then frees its storage when it owns it.
// 0x00000001405B6F60
void sub_00000001405B6F60(Object_1405B6F60* pFirst, Object_1405B6F60* pLast)
// iblis: differs the range is typed as the 0xC8-byte objects it destroys
{
    for (; pFirst != pLast; ++pFirst)
    {
        if (pFirst->pHandle)
        {
            sub_000000014094EC60(pFirst->pHandle);
        }
        if (pFirst->nCapacity >= 0)
        {
            void* pData = pFirst->pData;
            sub_0000000140BB4BD0()->Free(pData);
        }
    }
}
