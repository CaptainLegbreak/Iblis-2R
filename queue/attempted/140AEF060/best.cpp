// Destroys a cache object: frees the entries' objects and the two owned objects, closes the file, then every
// member array frees its blocks through its own allocator.
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject);

struct IAllocator_140AEF1F0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct Object_140AEF1F0;
void sub_0000000140AEF1F0(IAllocator_140AEF1F0* pAllocator, Object_140AEF1F0* pObject);   // 0x0000000140AEF1F0
struct Object_140AEF280;
void sub_0000000140AEF280(Object_140AEF280* pThis, unsigned int nPools);   // 0x0000000140AEF280

struct Owner_140AEF060
{
    IAllocator_140AEF1F0* pAllocator;
};

struct Deletable_140AEF060
{
    virtual void Delete(unsigned int nFlags);
};

struct Block_140AEF060
{
    IAllocator_140AEF1F0* pAllocator;       // 0x00
    void* pData;                            // 0x08

    ~Block_140AEF060() { pAllocator->Free(pData); }
};

struct Entry48_140AEF060
{
    IAllocator_140AEF1F0* pAllocator;       // 0x00
    void* pData;                            // 0x08
    char unk0x10[0x28 - 0x10];
    Object_140AEF1F0* pObject;              // 0x28
    char unk0x30[0x48 - 0x30];

    ~Entry48_140AEF060() { pAllocator->Free(pData); }
};

struct Entry18_140AEF060
{
    IAllocator_140AEF1F0* pAllocator;       // 0x00
    void* pData;                            // 0x08
    char unk0x10[0x08];

    ~Entry18_140AEF060() { pAllocator->Free(pData); }
};

template <class T> struct Array_140AEF060
{
    IAllocator_140AEF1F0* pAllocator;       // 0x00
    T* pData;                               // 0x08
    unsigned int nCount;                    // 0x10

    ~Array_140AEF060()
    {
        T* p = pData;
        for (unsigned int i = nCount; i; --i, ++p)
            p->~T();
        pAllocator->Free(pData);
    }
};

struct Pools_140AEF060
{
    IAllocator_140AEF1F0* pAllocator;       // 0x00
    Object_140AEF280* pData;                // 0x08
    unsigned int nCount;                    // 0x10

    ~Pools_140AEF060()
    {
        sub_0000000140AEF280(pData, nCount);
        pAllocator->Free(pData);
    }
};

struct Cache_140AEF060
{
    Owner_140AEF060* pOwner;                        // 0x00
    char unk0x08[0x38 - 0x08];
    void* hFile;                                    // 0x38
    Deletable_140AEF060* apObjects[2];              // 0x40
    Block_140AEF060 tBlock50;                       // 0x50
    char unk0x60[0x08];
    Array_140AEF060<Entry48_140AEF060> tEntries;    // 0x68
    Block_140AEF060 tBlock80;                       // 0x80
    char unk0x90[0x10];
    Array_140AEF060<Entry18_140AEF060> tA0;         // 0xA0
    Block_140AEF060 tBlockB8;                       // 0xB8
    char unkC8[0x08];
    Pools_140AEF060 tPools;                         // 0xD0

    ~Cache_140AEF060();
};

// 0x0000000140AEF060
Cache_140AEF060::~Cache_140AEF060()
{
    for (Entry48_140AEF060* p = tEntries.pData, *pEnd = tEntries.pData + tEntries.nCount; p != pEnd; ++p)
    {
        if (p->pObject)
            sub_0000000140AEF1F0(pOwner->pAllocator, p->pObject);
    }
    for (Deletable_140AEF060** pp = apObjects; pp != apObjects + 2; ++pp)
    {
        IAllocator_140AEF1F0* pAllocator = pOwner->pAllocator;
        Deletable_140AEF060* pObject = *pp;
        if (pObject)
        {
            pObject->Delete(0);
            pAllocator->Free(pObject);
        }
    }
    CloseHandle(hFile);
}
