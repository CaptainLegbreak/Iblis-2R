struct Owner_140EF8600;

struct Object_140EF8340
{
    virtual void Destroy(int nFlags);           // +0x00
};

struct Layer_140EF8340
{
    char pad000[0x28];
    int nValue;                                 // 0x28
};

struct Owner_140EF8340
{
    char pad000[0x138];
    Layer_140EF8340* pLayer;                    // 0x138
    char pad140[0x08];
    int nValue;                                 // 0x148
    char pad14C[0x94];
    Object_140EF8340* pObject;                  // 0x1E0
    void* pMemory;                              // 0x1E8
    char pad1F0[0x1A];
    bool bRecreate;                             // 0x20A
};

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs the allocator hook passes a flags argument the default implementation ignores
void sub_0000000140EF8A80(Owner_140EF8340* pOwner);   // 0x0000000140EF8A80
void sub_0000000140EF8420(Owner_140EF8600* pOwner);   // 0x0000000140EF8420
void sub_0000000140F570B0(Layer_140EF8340* pLayer);   // 0x0000000140F570B0

static __forceinline void Free_140EF8340(void* pMemory)
{
    if (g_0000000141CF8068)
        g_0000000141CF8068(pMemory, 0);
    else
        sub_0000000140771F10(pMemory, 0);
}

// Drops the scratch memory and the object, or makes the object again, then rebuilds when the object changed.
// 0x0000000140EF8340
void sub_0000000140EF8340(Owner_140EF8340* pOwner)
{
    if (pOwner->pMemory)
        Free_140EF8340(pOwner->pMemory);
    pOwner->pMemory = nullptr;
    Object_140EF8340* pOld = pOwner->pObject;
    if (pOwner->bRecreate)
    {
        sub_0000000140EF8A80(pOwner);
    }
    else
    {
        if (pOld)
        {
            pOld->Destroy(0);
            Free_140EF8340(pOld);
        }
        pOwner->pObject = nullptr;
    }
    if (pOld != pOwner->pObject)
    {
        sub_0000000140EF8420(reinterpret_cast<Owner_140EF8600*>(pOwner));
    }
    else if (Layer_140EF8340* pLayer = pOwner->pLayer)
    {
        pLayer->nValue = pOwner->nValue;
        sub_0000000140F570B0(pLayer);
    }
}
