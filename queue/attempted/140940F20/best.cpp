// Fills render state from a material's properties: the cull or fill mode at +0x60, the blend or depth mode
// at +0x64, the write mask at +0x68 and a sampler or texture mode at +0x110, then lets the state refresh itself.
struct Prop_140940F20
{
    int nId;            // 0x00
    int nValue;         // 0x04
    char pad08[0x20];
};

struct Slot_140940F20
{
    int nId;            // 0x00
    int nIndex;         // 0x04
};

struct Props_140940F20
{
    char pad00[0x10];
    Slot_140940F20* pTextures;     // 0x10
    unsigned int nTextures;        // 0x18
    char pad1C[0x4];
    Slot_140940F20* pBindings;     // 0x20
    unsigned int nBindings;        // 0x28
    char pad2C[0x4];
    Prop_140940F20* pProps;        // 0x30
    unsigned int nProps;           // 0x38

    __forceinline Prop_140940F20* Find(int nId)
    {
        for (unsigned int i = 0; i < nProps; ++i)
        {
            if (pProps[i].nId == nId)
                return &pProps[i];
        }
        return nullptr;
    }
    __forceinline int GetInt(int nId)
    {
        Prop_140940F20* p = Find(nId);
        return p != nullptr ? p->nValue : 0;
    }
    __forceinline bool GetBool(int nId)
    {
        Prop_140940F20* p = Find(nId);
        return p != nullptr && *(bool*)&p->nValue;
    }
};

struct Material_140940F20
{
    char pad00[0x10];
    int nType;                     // 0x10
    char pad14[0xC];
    Props_140940F20* pProps;       // 0x20
};

struct Resource_140940F20
{
    int nUnk00;
    int nKind;                     // 0x04
    char pad08[0x8];
    unsigned int nTexture;         // 0x10
    unsigned int nBuffer;          // 0x14
};

struct Context_140940F20
{
    char pad00[0x40];
    Resource_140940F20* pResources;   // 0x40
    char pad48[0xD8];
    char* pTextures;                  // 0x120
    char pad128[0x8];
    char* pBuffers;                   // 0x130
};

struct RenderState_140940F20
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Refresh();
    char pad08[0x58];
    unsigned char nCull;           // 0x60
    char pad61[0x3];
    int nBlend;                    // 0x64
    unsigned char nMask;           // 0x68
    char pad69[0xA7];
    int nFilter;                   // 0x110
};

extern int g_0000000141DCBCA0;   // 0x0000000141DCBCA0
extern int g_0000000141DCBC30;   // 0x0000000141DCBC30
extern int g_0000000141DCBC68;   // 0x0000000141DCBC68
extern int g_0000000141D64240;   // 0x0000000141D64240
extern int g_0000000141D641E4;   // 0x0000000141D641E4
extern int g_0000000141DCBBE8;   // 0x0000000141DCBBE8
extern int g_0000000141DCBB70;   // 0x0000000141DCBB70
extern int g_0000000141DCBBA8;   // 0x0000000141DCBBA8
extern int g_0000000141DCBBC8;   // 0x0000000141DCBBC8
extern int g_0000000141DCBC48;   // 0x0000000141DCBC48
extern int g_0000000141DCBBA0;   // 0x0000000141DCBBA0
extern int g_0000000141DCBC28;   // 0x0000000141DCBC28
extern int g_0000000141D64200;   // 0x0000000141D64200
// the invalid index
extern unsigned int g_0000000141C48F60;   // 0x0000000141C48F60

__forceinline unsigned char CullFromSides_140940F20(int nSides)
{
    switch (nSides)
    {
    case 0: return 2;
    case 1: return 2;
    case 2: return 2;
    case 3: return 2;
    case 4: return 2;
    case 5: return 0;
    default: return 2;
    }
}

__forceinline int BlendFromMode_140940F20(int nMode)
{
    switch (nMode)
    {
    case 0: return 1;
    case 1: return 0;
    case 2: return 3;
    case 3: return 2;
    case 4: return 4;
    case 5: return 4;
    default: return 4;
    }
}

__forceinline int BlendFromLegacy_140940F20(int nMode)
{
    switch (nMode)
    {
    case 0: return 1;
    case 1: return 0;
    case 2: return 3;
    case 3: return 2;
    default: return 1;
    }
}

// 0x0000000140940F20
void sub_0000000140940F20(RenderState_140940F20* pState, Material_140940F20* pMaterial, Context_140940F20* pContext)
{
    char aName[16];
    aName[0] = 0;
    if (pMaterial->nType == 0)
    {
        Prop_140940F20* p = pMaterial->pProps->Find(g_0000000141DCBCA0);
        pState->nCull = p != nullptr ? CullFromSides_140940F20(p->nValue) : 2;
    }
    else if (pMaterial->nType == 1)
    {
        Prop_140940F20* p = pMaterial->pProps->Find(g_0000000141DCBCA0);
        int nValue = p != nullptr ? p->nValue : 0;
        pState->nCull = (nValue == 1 || nValue == 2) ? 0 : 2;
    }

    Props_140940F20* pProps = pMaterial->pProps;
    int nLegacy = pProps->GetInt(g_0000000141DCBC30);
    int nUnused = pProps->GetInt(g_0000000141DCBC68);
    int nMode = pProps->GetInt(g_0000000141D64240);
    if (pProps->GetBool(g_0000000141D641E4))
        pState->nBlend = BlendFromMode_140940F20(nMode);
    else if (pProps->GetBool(g_0000000141DCBBE8))
        pState->nBlend = BlendFromLegacy_140940F20(nLegacy);
    else if (pProps->GetBool(g_0000000141DCBB70))
        pState->nBlend = 1;

    pState->nMask = 0;
    if (pMaterial->pProps->GetBool(g_0000000141DCBBA8))
    {
        pState->nMask ^= pMaterial->pProps->GetBool(g_0000000141DCBBC8) ? 2 : 0;
        pState->nMask ^= pMaterial->pProps->GetBool(g_0000000141DCBC48) ? 4 : 0;
        pState->nMask ^= pMaterial->pProps->GetBool(g_0000000141DCBBA0) ? 1 : 0;
    }
    if (pMaterial->pProps->GetBool(g_0000000141DCBC28))
        pState->nMask ^= 6;

    pState->nFilter = 0;
    pProps = pMaterial->pProps;
    int nId = g_0000000141D64200;
    bool bDone = false;
    for (unsigned int i = 0; i < pProps->nBindings; ++i)
    {
        if (pProps->pBindings[i].nId == nId)
        {
            for (Slot_140940F20* p = pProps->pTextures; p != pProps->pTextures + pProps->nTextures; ++p)
            {
                if (p->nId == (int)(i + 100))
                {
                    unsigned int nIndex = p->nIndex;
                    if (nIndex != g_0000000141C48F60)
                    {
                        Resource_140940F20* pResource = &pContext->pResources[nIndex];
                        if (pResource->nKind == 0x19)
                        {
                            int nFilter;
                            if (pResource->nTexture != g_0000000141C48F60)
                                nFilter = *(int*)(pContext->pTextures + ((unsigned long long)pResource->nTexture << 5));
                            else if (pResource->nBuffer != g_0000000141C48F60)
                                nFilter = *(int*)(pContext->pBuffers + ((unsigned long long)pResource->nBuffer << 6));
                            else
                                goto refresh;
                            if ((unsigned int)nFilter <= 2)
                                pState->nFilter = nFilter;
                        }
                        goto refresh;
                    }
                    break;
                }
            }
            break;
        }
    }
    {
        Prop_140940F20* p = pProps->Find(nId);
        if (p != nullptr)
            pState->nFilter = p->nValue;
    }
refresh:
    (void)nUnused;
    (void)aName;
    pState->Refresh();
}
