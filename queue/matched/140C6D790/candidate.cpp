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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_0000000141788AB8;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141791298[];   // 0x0000000141791298

class Element_140C6D790
{
public:
    virtual void Destroy(unsigned int nFlags);
};

struct Node_140C6D790
{
    const void* pVtbl;                      // 0x00
    int nType;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28
    void* p30;                              // 0x30
    void* p38;                              // 0x38
    void* p40;                              // 0x40

    Node_140C6D790()
    {
        nType = 0x18;
        p10 = nullptr;
        pVtbl = g_0000000141791298;
        p18 = nullptr;
        p20 = nullptr;
        n28 = 0;
        p30 = nullptr;
        p38 = nullptr;
        p40 = nullptr;
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Object_140C6D790
{
    char _unk0x00[0x40];
    Element_140C6D790* pElement;            // 0x40
    unsigned char bDirty;                   // 0x48
    char _unk0x49[0x17];
    unsigned char bReady;                   // 0x60
};

// Clears the ready flag, marks the object dirty and replaces its element with a fresh empty one of type 0x18.
// 0x0000000140C6D790
void sub_0000000140C6D790(Object_140C6D790* pObject)
{
    pObject->bReady = 0;
    pObject->bDirty = 1;
    void* pMemory = GetAllocator()->Allocate(0x48, 0x10);
    Node_140C6D790* pNode = pMemory ? new (pMemory) Node_140C6D790() : nullptr;
    Element_140C6D790* pOld = pObject->pElement;
    pObject->pElement = reinterpret_cast<Element_140C6D790*>(pNode);
    if (pOld)
        pOld->Destroy(1);
}
