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

// Installs the default allocator on first use.
inline IAllocator* GetAllocator()
{
    if (!g_0000000141F2E780)
    {
        g_0000000141F2E6B8.pVtbl = g_0000000141788AB8;
        g_0000000141F2E780 = reinterpret_cast<IAllocator*>(&g_0000000141F2E6B8);
    }
    return g_0000000141F2E780;
}

extern const char g_00000001417320E0[];   // 0x00000001417320E0

class Element_140C73A00
{
public:
    virtual void Destroy(unsigned int nFlags);
};

struct Node_140C73A00
{
    const void* pVtbl;                      // 0x00
    int nType;                              // 0x08
    void* p10;                              // 0x10
    void* p18;                              // 0x18
    void* p20;                              // 0x20
    int n28;                                // 0x28

    Node_140C73A00() : p10(nullptr), p18(nullptr), p20(nullptr), n28(0)
    {
        pVtbl = g_00000001417320E0;
        nType = 0x19;
    }
};

inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }

struct Object_140C73A00
{
    char _unk0x00[0x40];
    Element_140C73A00* pElement;            // 0x40
    unsigned char bDirty;                   // 0x48
    char _unk0x49[0x17];
    unsigned char bReady;                   // 0x60
};

// Clears the ready flag, marks the object dirty and replaces its element with a fresh empty one of type 0x19.
// 0x0000000140C73A00
void sub_0000000140C73A00(Object_140C73A00* pObject)
{
    pObject->bReady = 0;
    pObject->bDirty = 1;
    void* pMemory = GetAllocator()->Allocate(0x30, 0x10);
    Node_140C73A00* pNode = pMemory ? new (pMemory) Node_140C73A00() : nullptr;
    Element_140C73A00* pOld = pObject->pElement;
    pObject->pElement = reinterpret_cast<Element_140C73A00*>(pNode);
    if (pOld)
        pOld->Destroy(1);
}
