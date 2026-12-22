// iblis: eh:sc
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
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141F2E6B8
extern IAllocator* g_pAllocator;   // 0x0000000141F2E780

inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

struct Span_140B22B00
{
    const char* pData;
    unsigned long long nSize;
    Span_140B22B00(const Span_140B22B00& o) : pData(o.pData), nSize(o.nSize) {}
};

struct Object_140B22B00
{
    char unk0x00[0x28];

    static void* operator new(unsigned long long nSize)
    {
        void* pMemory = GetAllocator()->Allocate(nSize, 0x10);
        if (!pMemory)
            return nullptr;
        return pMemory;
    }
    static void operator delete(void* pMemory, unsigned long long nSize);   // 0x00000001405B4DA0
    Object_140B22B00(void* pOwner, Span_140B22B00 tName);   // 0x0000000140B22C60
};

// Owns the object; empty after a move.
struct Ptr_140B22B00
{
    Object_140B22B00* pObject;
    Ptr_140B22B00(Object_140B22B00* p) : pObject(p) {}
    Ptr_140B22B00(const Ptr_140B22B00& o) : pObject(o.pObject) {}
    ~Ptr_140B22B00();
};

struct Owner_140B22B00
{
    Ptr_140B22B00 sub_0000000140B22B00(const Span_140B22B00* pName);
};

// 0x0000000140B22B00
Ptr_140B22B00 Owner_140B22B00::sub_0000000140B22B00(const Span_140B22B00* pName)
{
    return Ptr_140B22B00(new Object_140B22B00(this, *pName));
}
