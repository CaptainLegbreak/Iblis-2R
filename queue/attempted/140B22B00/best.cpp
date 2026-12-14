struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
struct DefaultAllocator
{
    const void* pVtbl;
};
extern const char g_0000000141788AB8[];   // 0x0000000141788AB8
extern DefaultAllocator g_0000000141F2E6B8;   // 0x0000000141F2E6B8
extern IAllocator* g_0000000141F2E780;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct Span_140B22B00
{
    const char* pData;
    unsigned long long nSize;
    Span_140B22B00(const Span_140B22B00& o) : pData(o.pData), nSize(o.nSize) {}
};

struct Object_140B22B00
{
    char unk0x00[0x28];
    Object_140B22B00(void* pOwner, Span_140B22B00 tName);   // 0x0000000140B22C60
};

struct Ptr_140B22B00
{
    Object_140B22B00* pObject;
    Ptr_140B22B00(Object_140B22B00* p) : pObject(p) {}
    Ptr_140B22B00(const Ptr_140B22B00& o) : pObject(o.pObject) {}
};

// 0x0000000140B22B00
Ptr_140B22B00 sub_0000000140B22B00(void* pOwner, const Span_140B22B00* pName)
{
    return Ptr_140B22B00(new (GetAllocator()->Allocate(0x28, 0x10)) Object_140B22B00(pOwner, *pName));
}
