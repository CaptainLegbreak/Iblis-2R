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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// The inlined operator delete: installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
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
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct Table_140B8FC70;
void sub_0000000140B8FC70(Table_140B8FC70* pThis);   // 0x0000000140B8FC70
void sub_0000000140C722F0(void* pMember);   // 0x0000000140C722F0
struct List_0000000140C9BBD0;
void sub_0000000140C72280(List_0000000140C9BBD0* pList);   // 0x0000000140C72280

struct Array_140C721E0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    long long nCapacity;                    // 0x10
};

struct Object_140C721E0
{
    char _unk0x00[0x18];
    char aMember18[0x28];                   // 0x18, a List_0000000140C9BBD0
    Array_140C721E0 tArray;                 // 0x40
    char _unk0x58[0x08];
    char aMember60[0x20];                   // 0x60
    char aMember80[0x18];                   // 0x80
};

// 0x0000000140C721E0
void sub_0000000140C721E0(void* pUnused, Object_140C721E0* pObject)
{
    if (!pObject)
        return;
    sub_0000000140B8FC70((Table_140B8FC70*)pObject->aMember80);
    sub_0000000140C722F0(pObject->aMember60);
    if (pObject->tArray.nCapacity >= 0)
    {
        void* pData = pObject->tArray.pData;
        sub_0000000140B3AC60()->Free(pData);
        pObject->tArray.pData = 0;
    }
    sub_0000000140C72280(reinterpret_cast<List_0000000140C9BBD0*>(pObject->aMember18));
    GetAllocator()->Free(pObject);
}
