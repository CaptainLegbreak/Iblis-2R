// Destructor of a blz vector of 0x3C0-byte entries, each holding a blz vector (+0x00) and a member at +0x28
// (destroyed by 0x1400B3340): destroys the entries, then frees its own buffer and clears the pointer.

struct DamageAllocator;
struct DamageAllocatorVTable
{
    void (*pReserved[4])();
    void (*pfFree)(DamageAllocator*, void*);
};
struct DamageAllocator
{
    const DamageAllocatorVTable* pVTable;
};
DamageAllocator* FOG_GetAllocator();   // 0x00000001412063C0

struct sub_00000001400ADAD0_Member
{
    ~sub_00000001400ADAD0_Member();   // 0x00000001400B3340
};

struct sub_00000001400ADAD0_EntryVector
{
    void* pData;                                       // +0x00
    unsigned long long nSize;                          // +0x08
    long long nCapacity;                               // +0x10

    ~sub_00000001400ADAD0_EntryVector()
    {
        if (nCapacity >= 0)
        {
            void* pMemory = pData;
            DamageAllocator* pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pMemory);
        }
    }
};

struct sub_00000001400ADAD0_Entry
{
    sub_00000001400ADAD0_EntryVector tVector;          // +0x00
    unsigned long long nUnk18;                         // +0x18
    unsigned long long nUnk20;                         // +0x20
    sub_00000001400ADAD0_Member tMember;               // +0x28
    char _unk0x29[0x397];
};

struct sub_00000001400ADAD0_Vector
{
    sub_00000001400ADAD0_Entry* pData;                 // +0x00
    unsigned long long nSize;                          // +0x08
    long long nCapacity;                               // +0x10

    ~sub_00000001400ADAD0_Vector();
};

// 0x00000001400ADAD0
sub_00000001400ADAD0_Vector::~sub_00000001400ADAD0_Vector()
{
    sub_00000001400ADAD0_Entry* pEnd = pData + nSize;
    for (sub_00000001400ADAD0_Entry* pEntry = pData; pEntry != pEnd; ++pEntry)
    {
        pEntry->~sub_00000001400ADAD0_Entry();
    }
    if (nCapacity >= 0)
    {
        void* pMemory = pData;
        DamageAllocator* pAllocator = FOG_GetAllocator();
        pAllocator->pVTable->pfFree(pAllocator, pMemory);
        pData = nullptr;
    }
}
