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
extern const char g_000000014169B820[];   // 0x000000014169B820
extern DefaultAllocator g_DefaultAllocator;   // 0x0000000141E3F448
extern IAllocator* g_pAllocator;   // 0x0000000141E3F510

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_pAllocator)
    {
        g_DefaultAllocator.pVtbl = g_000000014169B820;
        g_pAllocator = reinterpret_cast<IAllocator*>(&g_DefaultAllocator);
    }
    return g_pAllocator;
}

extern const char g_0000000141645A60[];   // 0x0000000141645A60

class Element_140BF84E0
{
public:
    virtual void Destroy(unsigned int nFlags);
};

struct Node_140BF84E0
{
    const void* pVtbl;                      // 0x00
    int nType;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28

    Node_140BF84E0() : p10(nullptr), p18(nullptr), p20(nullptr), n28(0)
    {
        pVtbl = g_0000000141645A60;
        nType = 0x19;
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Object_140BF84E0
{
    char _unk0x00[0x40];
    Element_140BF84E0* pElement;            // 0x40
    unsigned char bDirty;                   // 0x48
    char _unk0x49[0x17];
    unsigned char bReady;                   // 0x60
};

// Clears the ready flag, marks the object dirty and replaces its element with a fresh empty one of type 0x19.
// 0x0000000140BF84E0
void sub_0000000140BF84E0(Object_140BF84E0* pObject)
{
    pObject->bReady = 0;
    pObject->bDirty = 1;
    void* pMemory = GetAllocator()->Allocate(0x30, 0x10);
    Node_140BF84E0* pNode = pMemory ? new (pMemory) Node_140BF84E0() : nullptr;
    Element_140BF84E0* pOld = pObject->pElement;
    pObject->pElement = reinterpret_cast<Element_140BF84E0*>(pNode);
    if (pOld)
        pOld->Destroy(1);
}
