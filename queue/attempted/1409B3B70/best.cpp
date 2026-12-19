// Fills render state from a material's properties: the cull or fill mode at +0x60, the blend or depth mode
// at +0x64, the write mask at +0x68 and a sampler or texture mode at +0x110, then lets the state refresh itself.
struct Prop_1409B3B70
{
    int nId;            // 0x00
    int nValue;         // 0x04
    char pad08[0x20];
};

struct Slot_1409B3B70
{
    int nId;            // 0x00
    int nIndex;         // 0x04
};

struct Props_1409B3B70
{
    char pad00[0x10];
    Slot_1409B3B70* pTextures;     // 0x10
    unsigned int nTextures;        // 0x18
    char pad1C[0x4];
    Slot_1409B3B70* pBindings;     // 0x20
    unsigned int nBindings;        // 0x28
    char pad2C[0x4];
    Prop_1409B3B70* pProps;        // 0x30
    unsigned int nProps;           // 0x38

    __forceinline Prop_1409B3B70* Find(int nId)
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
        Prop_1409B3B70* p = Find(nId);
        return p != nullptr ? p->nValue : 0;
    }
    __forceinline bool GetBool(int nId)
    {
        Prop_1409B3B70* p = Find(nId);
        return p != nullptr && *(bool*)&p->nValue;
    }
};

struct Material_1409B3B70
{
    char pad00[0x10];
    int nType;                     // 0x10
    char pad14[0xC];
    Props_1409B3B70* pProps;       // 0x20
};

struct Resource_1409B3B70
{
    int nUnk00;
    int nKind;                     // 0x04
    char pad08[0x8];
    unsigned int nTexture;         // 0x10
    unsigned int nBuffer;          // 0x14
};

struct Context_1409B3B70
{
    char pad00[0x40];
    Resource_1409B3B70* pResources;   // 0x40
    char pad48[0xD8];
    char* pTextures;                  // 0x120
    char pad128[0x8];
    char* pBuffers;                   // 0x130
};

struct RenderState_1409B3B70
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

extern int g_0000000141EBB074;   // 0x0000000141EBB074
extern int g_0000000141EBB004;   // 0x0000000141EBB004
extern int g_0000000141EBB03C;   // 0x0000000141EBB03C
extern int g_0000000141E534F0;   // 0x0000000141E534F0
extern int g_0000000141E53494;   // 0x0000000141E53494
extern int g_0000000141EBAFBC;   // 0x0000000141EBAFBC
extern int g_0000000141EBAF44;   // 0x0000000141EBAF44
extern int g_0000000141EBAF7C;   // 0x0000000141EBAF7C
extern int g_0000000141EBAF9C;   // 0x0000000141EBAF9C
extern int g_0000000141EBB01C;   // 0x0000000141EBB01C
extern int g_0000000141EBAF74;   // 0x0000000141EBAF74
extern int g_0000000141EBAFFC;   // 0x0000000141EBAFFC
extern int g_0000000141E534B0;   // 0x0000000141E534B0
// the invalid index
extern unsigned int g_0000000141D38140;   // 0x0000000141D38140

__forceinline unsigned char CullFromSides_1409B3B70(int nSides)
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

__forceinline int BlendFromMode_1409B3B70(int nMode)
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

__forceinline int BlendFromLegacy_1409B3B70(int nMode)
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

// 0x00000001409B3B70
void sub_00000001409B3B70(RenderState_1409B3B70* pState, Material_1409B3B70* pMaterial, Context_1409B3B70* pContext)
{
    char aName[16];
    aName[0] = 0;
    if (pMaterial->nType == 0)
    {
        Prop_1409B3B70* p = pMaterial->pProps->Find(g_0000000141EBB074);
        pState->nCull = p != nullptr ? CullFromSides_1409B3B70(p->nValue) : 2;
    }
    else if (pMaterial->nType == 1)
    {
        Prop_1409B3B70* p = pMaterial->pProps->Find(g_0000000141EBB074);
        int nValue = p != nullptr ? p->nValue : 0;
        pState->nCull = (nValue == 1 || nValue == 2) ? 0 : 2;
    }

    Props_1409B3B70* pProps = pMaterial->pProps;
    int nLegacy = pProps->GetInt(g_0000000141EBB004);
    int nUnused = pProps->GetInt(g_0000000141EBB03C);
    int nMode = pProps->GetInt(g_0000000141E534F0);
    if (pProps->GetBool(g_0000000141E53494))
        pState->nBlend = BlendFromMode_1409B3B70(nMode);
    else if (pProps->GetBool(g_0000000141EBAFBC))
        pState->nBlend = BlendFromLegacy_1409B3B70(nLegacy);
    else if (pProps->GetBool(g_0000000141EBAF44))
        pState->nBlend = 1;

    pState->nMask = 0;
    if (pMaterial->pProps->GetBool(g_0000000141EBAF7C))
    {
        pState->nMask ^= pMaterial->pProps->GetBool(g_0000000141EBAF9C) ? 2 : 0;
        pState->nMask ^= pMaterial->pProps->GetBool(g_0000000141EBB01C) ? 4 : 0;
        pState->nMask ^= pMaterial->pProps->GetBool(g_0000000141EBAF74) ? 1 : 0;
    }
    if (pMaterial->pProps->GetBool(g_0000000141EBAFFC))
        pState->nMask ^= 6;

    pState->nFilter = 0;
    pProps = pMaterial->pProps;
    int nId = g_0000000141E534B0;
    bool bDone = false;
    for (unsigned int i = 0; i < pProps->nBindings; ++i)
    {
        if (pProps->pBindings[i].nId == nId)
        {
            for (Slot_1409B3B70* p = pProps->pTextures; p != pProps->pTextures + pProps->nTextures; ++p)
            {
                if (p->nId == (int)(i + 100))
                {
                    unsigned int nIndex = p->nIndex;
                    if (nIndex != g_0000000141D38140)
                    {
                        Resource_1409B3B70* pResource = &pContext->pResources[nIndex];
                        if (pResource->nKind == 0x19)
                        {
                            int nFilter;
                            if (pResource->nTexture != g_0000000141D38140)
                                nFilter = *(int*)(pContext->pTextures + ((unsigned long long)pResource->nTexture << 5));
                            else if (pResource->nBuffer != g_0000000141D38140)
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
        Prop_1409B3B70* p = pProps->Find(nId);
        if (p != nullptr)
            pState->nFilter = p->nValue;
    }
refresh:
    (void)nUnused;
    (void)aName;
    pState->Refresh();
}
