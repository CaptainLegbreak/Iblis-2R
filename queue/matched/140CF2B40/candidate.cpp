struct IAllocator
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct Table_140C0A940;
void sub_0000000140C0A940(Table_140C0A940* pThis);   // 0x0000000140C0A940
void sub_0000000140CF2C50(void* pMember);   // 0x0000000140CF2C50
struct List_0000000140D1E7E0;
void sub_0000000140CF2BE0(List_0000000140D1E7E0* pList);   // 0x0000000140CF2BE0

struct Array_140CF2B40
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};

struct Object_140CF2B40
{
    char _unk0x00[0x18];
    char aMember18[0x28];                   // 0x18, a List_0000000140D1E7E0
    Array_140CF2B40 tArray;                 // 0x40
    char _unk0x58[0x08];
    char aMember60[0x20];                   // 0x60
    char aMember80[0x18];                   // 0x80
};

// 0x0000000140CF2B40
void sub_0000000140CF2B40(void* pUnused, Object_140CF2B40* pObject)
{
    if (!pObject)
        return;
    sub_0000000140C0A940((Table_140C0A940*)pObject->aMember80);
    sub_0000000140CF2C50(pObject->aMember60);
    if (pObject->tArray.nCapacity >= 0)
    {
        void* pData = pObject->tArray.pData;
        sub_0000000140BB4BD0()->Free(pData);
        pObject->tArray.pData = 0;
    }
    sub_0000000140CF2BE0(reinterpret_cast<List_0000000140D1E7E0*>(pObject->aMember18));
    GetAllocator()->Free(pObject);
}
