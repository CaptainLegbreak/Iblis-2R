// Destroys a cache object: frees the entries' objects and the two owned objects, closes the file, then every
// member array frees its blocks through its own allocator.
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct IAllocator_140B69160
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Object_140B69160;
void sub_0000000140B69160(IAllocator_140B69160* pAllocator, Object_140B69160* pObject);   // 0x0000000140B69160
struct Object_140B691F0;
void sub_0000000140B691F0(Object_140B691F0* pThis, unsigned int nPools);   // 0x0000000140B691F0

struct Owner_140B68FD0
{
    IAllocator_140B69160* pAllocator;
};

struct Deletable_140B68FD0
{
    virtual void Delete(unsigned int nFlags);
};

struct Block_140B68FD0
{
    IAllocator_140B69160* pAllocator;       // 0x00
    void* pData;                            // 0x08

    ~Block_140B68FD0() { pAllocator->Free(pData); }
};

struct Entry48_140B68FD0
{
    IAllocator_140B69160* pAllocator;       // 0x00
    void* pData;                            // 0x08
    char unk0x10[0x28 - 0x10];
    Object_140B69160* pObject;              // 0x28
    char unk0x30[0x48 - 0x30];

    ~Entry48_140B68FD0() { pAllocator->Free(pData); }
};

struct Entry18_140B68FD0
{
    IAllocator_140B69160* pAllocator;       // 0x00
    void* pData;                            // 0x08
    char unk0x10[0x08];

    ~Entry18_140B68FD0() { pAllocator->Free(pData); }
};

template <class T> struct Array_140B68FD0
{
    IAllocator_140B69160* pAllocator;       // 0x00
    T* pData;                               // 0x08
    unsigned int nCount;                    // 0x10

    ~Array_140B68FD0()
    {
        T* p = pData;
        for (unsigned int i = nCount; i; --i, ++p)
            p->~T();
        pAllocator->Free(pData);
    }
};

struct Pools_140B68FD0
{
    IAllocator_140B69160* pAllocator;       // 0x00
    Object_140B691F0* pData;                // 0x08
    unsigned int nCount;                    // 0x10

    ~Pools_140B68FD0()
    {
        sub_0000000140B691F0(pData, nCount);
        pAllocator->Free(pData);
    }
};

struct Cache_140B68FD0
{
    Owner_140B68FD0* pOwner;                        // 0x00
    char unk0x08[0x38 - 0x08];
    void* hFile;                                    // 0x38
    Deletable_140B68FD0* apObjects[2];              // 0x40
    Block_140B68FD0 tBlock50;                       // 0x50
    char unk0x60[0x08];
    Array_140B68FD0<Entry48_140B68FD0> tEntries;    // 0x68
    Block_140B68FD0 tBlock80;                       // 0x80
    char unk0x90[0x10];
    Array_140B68FD0<Entry18_140B68FD0> tA0;         // 0xA0
    Block_140B68FD0 tBlockB8;                       // 0xB8
    char unkC8[0x08];
    Pools_140B68FD0 tPools;                         // 0xD0

    ~Cache_140B68FD0();
};

// 0x0000000140B68FD0
Cache_140B68FD0::~Cache_140B68FD0()
{
    for (Entry48_140B68FD0* p = tEntries.pData, *pEnd = tEntries.pData + tEntries.nCount; p != pEnd; ++p)
    {
        if (p->pObject)
            sub_0000000140B69160(pOwner->pAllocator, p->pObject);
    }
    for (Deletable_140B68FD0** pp = apObjects; pp != apObjects + 2; ++pp)
    {
        IAllocator_140B69160* pAllocator = pOwner->pAllocator;
        Deletable_140B68FD0* pObject = *pp;
        if (pObject)
        {
            pObject->Delete(0);
            pAllocator->Free(pObject);
        }
    }
    CloseHandle(hFile);
}
