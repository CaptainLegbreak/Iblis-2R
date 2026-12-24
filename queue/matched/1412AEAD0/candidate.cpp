// 0x00000001412AEAD0  deleting destructor: destroys the three members at 0x1A0, 0xA0 and 0x80, frees the three owned
// buffers (0x68, cleared after, then 0x38 and 0x10), leaves the base vtable and frees the object when asked

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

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
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448

__forceinline IAllocator* GetAllocator()
{
    IAllocator* pAllocator = g_pAllocator;
    if (!pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        pAllocator = (IAllocator*)&g_DefaultAllocator;
        g_pAllocator = pAllocator;
    }
    return pAllocator;
}

struct Buffer_1412AEAD0
{
    void* pData;               // 0x00
    unsigned long long nSize;  // 0x08
    long long nCapacity;       // 0x10

    __forceinline void FreeData()
    {
        if (nCapacity >= 0)
        {
            void* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

extern const char g_0000000141670118[];   // 0x0000000141670118

struct Object_1412AEBC0;
struct Object_1412AEC60;
struct Table_1407DA990;
void sub_00000001412AEBC0(Object_1412AEBC0* pMember);   // 0x00000001412AEBC0
void sub_00000001412AEC60(Object_1412AEC60* pMember);   // 0x00000001412AEC60
void sub_00000001412AEDC0(Table_1407DA990* pMember);   // 0x00000001412AEDC0

struct Object_1412AEAD0
{
    const void* pVtbl;               // 0x000
    char aUnknown8[8];
    Buffer_1412AEAD0 tFirst;         // 0x010
    char aUnknown28[0x10];
    Buffer_1412AEAD0 tSecond;        // 0x038
    char aUnknown50[0x18];
    Buffer_1412AEAD0 tThird;         // 0x068
    char tMember80[0x20];            // 0x080
    char tMemberA0[0x100];           // 0x0A0
    char tMember1A0[0x10];           // 0x1A0
};

// 0x00000001412AEAD0
Object_1412AEAD0* sub_00000001412AEAD0(Object_1412AEAD0* pThis, unsigned int nFlags)
{
    sub_00000001412AEBC0(reinterpret_cast<Object_1412AEBC0*>(pThis->tMember1A0));
    sub_00000001412AEC60(reinterpret_cast<Object_1412AEC60*>(pThis->tMemberA0));
    sub_00000001412AEDC0(reinterpret_cast<Table_1407DA990*>(pThis->tMember80));
    if (pThis->tThird.nCapacity >= 0)
    {
        void* p = pThis->tThird.pData;
        sub_0000000140B3AC60()->Free(p);
        pThis->tThird.pData = 0;
    }
    pThis->tSecond.FreeData();
    pThis->tFirst.FreeData();
    pThis->pVtbl = g_0000000141670118;
    if (nFlags & 1)
        GetAllocator()->Free(pThis);
    return pThis;
}
