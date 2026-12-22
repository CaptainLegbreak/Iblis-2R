// 0x0000000140C6EB30  sets the owner's flag, makes a new node of kind 0x11 (three empty strings) from the default
// allocator and puts it in place of the old one, which is deleted through its virtual destructor
struct IAllocator
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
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

inline void* operator new(unsigned long long, void* pWhere) noexcept { return pWhere; }

struct String_140C6EB30
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char aInline[0x10];
    __forceinline void Init()
    {
        nSize = 0;
        pData = aInline;
        nCapacity = 0x800000000000000FULL;
        *pData = 0;
    }
};

extern const char g_0000000141791410[];   // 0x0000000141791410

struct Node_140C6EB30
{
    const void* pVtbl;                      // 0x00
    int nKind;                              // 0x08
    unsigned long long n10;                 // 0x10
    unsigned long long n18;                 // 0x18
    unsigned long long n20;                 // 0x20
    int n28;                                // 0x28
    char pad2C[0x0C];
    String_140C6EB30 tFirst;                // 0x38
    String_140C6EB30 tSecond;               // 0x60
    char pad88[0x11];
    bool b99;                               // 0x99
    char pad9A[6];
    String_140C6EB30 tThird;                // 0xA0

    __forceinline Node_140C6EB30()
    {
        nKind = 0x11;
        n10 = 0;
        n18 = 0;
        n20 = 0;
        n28 = 0;
        pVtbl = g_0000000141791410;
        tFirst.Init();
        tSecond.Init();
        b99 = false;
        tThird.Init();
    }
};

struct INode_140C6EB30
{
    virtual void Delete(unsigned int nFlags);
};

struct Owner_140C6EB30
{
    char pad00[0x40];
    INode_140C6EB30* pNode;                 // 0x40
    bool b48;                               // 0x48

    void sub_0000000140C6EB30();
};

// 0x0000000140C6EB30
void Owner_140C6EB30::sub_0000000140C6EB30()
{
    b48 = true;
    void* pMemory = GetAllocator()->Allocate(0xC8, 0x10);
    INode_140C6EB30* pNew = reinterpret_cast<INode_140C6EB30*>(pMemory ? new (pMemory) Node_140C6EB30() : nullptr);
    INode_140C6EB30* pOld = pNode;
    pNode = pNew;
    if (pOld)
        pOld->Delete(1);
}
