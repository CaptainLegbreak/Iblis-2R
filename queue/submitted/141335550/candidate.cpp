// 0x0000000141335550  deleting destructor: destroys the three members at 0x1A0, 0xA0 and 0x80, frees the three owned
// buffers (0x68, cleared after, then 0x38 and 0x10), leaves the base vtable and frees the object when asked

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct IAllocator
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8

__forceinline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_0000000141F2E780;
    if (!pAllocator)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        pAllocator = (IAllocator*)&g_0000000141F2E6B8;
        g_0000000141F2E780 = pAllocator;
    }
    return pAllocator;
}

struct Buffer_141335550
{
    void* pData;               // 0x00
    unsigned long long nSize;  // 0x08
    long long nCapacity;       // 0x10

    __forceinline void FreeData()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

extern const char g_000000014175CFD0[];   // 0x000000014175CFD0

struct Object_141335640;
struct Object_1413356E0;
struct Table_14084BAD0;
void sub_0000000141335640(Object_141335640* pMember);   // 0x0000000141335640
void sub_00000001413356E0(Object_1413356E0* pMember);   // 0x00000001413356E0
void sub_0000000141335840(Table_14084BAD0* pMember);   // 0x0000000141335840

struct Object_141335550
{
    const void* pVtbl;               // 0x000
    char aUnknown8[8];
    Buffer_141335550 tFirst;         // 0x010
    char aUnknown28[0x10];
    Buffer_141335550 tSecond;        // 0x038
    char aUnknown50[0x18];
    Buffer_141335550 tThird;         // 0x068
    char tMember80[0x20];            // 0x080
    char tMemberA0[0x100];           // 0x0A0
    char tMember1A0[0x10];           // 0x1A0
};

// 0x0000000141335550
Object_141335550* sub_0000000141335550(Object_141335550* pThis, unsigned int nFlags)
{
    sub_0000000141335640(reinterpret_cast<Object_141335640*>(pThis->tMember1A0));
    sub_00000001413356E0(reinterpret_cast<Object_1413356E0*>(pThis->tMemberA0));
    sub_0000000141335840(reinterpret_cast<Table_14084BAD0*>(pThis->tMember80));
    if (pThis->tThird.nCapacity >= 0)
    {
        void* p = pThis->tThird.pData;
        sub_0000000140BB4BD0()->Free(p);
        pThis->tThird.pData = 0;
    }
    pThis->tSecond.FreeData();
    pThis->tFirst.FreeData();
    pThis->pVtbl = g_000000014175CFD0;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
