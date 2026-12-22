struct Owner_140F7C930;

struct Object_140F7C670
{
    virtual void Destroy(int nFlags);           // +0x00
};

struct Layer_140F7C670
{
    char pad000[0x28];
    int nValue;                                 // 0x28
};

struct Owner_140F7C670
{
    char pad000[0x138];
    Layer_140F7C670* pLayer;                    // 0x138
    char pad140[0x08];
    int nValue;                                 // 0x148
    char pad14C[0x94];
    Object_140F7C670* pObject;                  // 0x1E0
    void* pMemory;                              // 0x1E8
    char pad1F0[0x1A];
    bool bRecreate;                             // 0x20A
};

typedef void (*Free_0000000140614050)(void* pMemory, int nFlags);
extern Free_0000000140614050 g_0000000141DE7278;   // 0x0000000141DE7278
void sub_00000001407E3030(void* pMemory, int nFlags);   // 0x00000001407E3030
// iblis: differs the allocator hook passes a flags argument the default implementation ignores
void sub_0000000140F7CDB0(Owner_140F7C670* pOwner);   // 0x0000000140F7CDB0
void sub_0000000140F7C750(Owner_140F7C930* pOwner);   // 0x0000000140F7C750
void sub_0000000140FDB380(Layer_140F7C670* pLayer);   // 0x0000000140FDB380

static __forceinline void Free_140F7C670(void* pMemory)
{
    if (g_0000000141DE7278)
        g_0000000141DE7278(pMemory, 0);
    else
        sub_00000001407E3030(pMemory, 0);
}

// Drops the scratch memory and the object, or makes the object again, then rebuilds when the object changed.
// 0x0000000140F7C670
void sub_0000000140F7C670(Owner_140F7C670* pOwner)
{
    if (pOwner->pMemory)
        Free_140F7C670(pOwner->pMemory);
    pOwner->pMemory = nullptr;
    Object_140F7C670* pOld = pOwner->pObject;
    if (pOwner->bRecreate)
    {
        sub_0000000140F7CDB0(pOwner);
    }
    else
    {
        if (pOld)
        {
            pOld->Destroy(0);
            Free_140F7C670(pOld);
        }
        pOwner->pObject = nullptr;
    }
    if (pOld != pOwner->pObject)
    {
        sub_0000000140F7C750(reinterpret_cast<Owner_140F7C930*>(pOwner));
    }
    else if (Layer_140F7C670* pLayer = pOwner->pLayer)
    {
        pLayer->nValue = pOwner->nValue;
        sub_0000000140FDB380(pLayer);
    }
}
