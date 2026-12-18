// Frees the buffer of the record (+0x00) through the Fog allocator unless its capacity (+0x10) is negative
// (borrowed); returns true. Written from the disassembly.

struct DamageAllocator
{
    virtual void Virtual00(); virtual void Virtual01(); virtual void Virtual02(); virtual void Virtual03();
    virtual void Free(void* pMemory);
};

struct sub_0000000141581A10_Buffer
{
    void* pData;                                     // +0x00
    char _unk0x08[0x8];
    long long nCapacity;                             // +0x10
};

DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

// 0x0000000141581A10
bool sub_0000000141581A10(void* pUnused, sub_0000000141581A10_Buffer* pBuffer)
{
    if (pBuffer->nCapacity >= 0)
    {
        void* pData = pBuffer->pData;
        FOG_GetAllocator()->Free(pData);
    }
    return true;
}
