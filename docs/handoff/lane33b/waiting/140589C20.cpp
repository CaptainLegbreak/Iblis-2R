struct Link_1405895A0
{
    Link_1405895A0* pNext;                  // 0x00
    Link_1405895A0* pPrev;                  // 0x08
};

struct Texture_140589C20
{
    char unk0x00[0x18];
    void* p18;                              // 0x18
};

struct Sprite_140589C20
{
    char unk0x00[0x10];
    unsigned int nTexture;                  // 0x10
    int nX;                                 // 0x14
    int nY;                                 // 0x18
    bool bActive;                           // 0x1C
    char unk0x1D[0x20 - 0x1D];
    unsigned int nWidth;                    // 0x20
    unsigned int nHeight;                   // 0x24
    char unk0x28[0x30 - 0x28];
    void* p30;                              // 0x30
    char unk0x38[0x40 - 0x38];
    int nLastUsedFrame;                     // 0x40
    char unk0x44[0x48 - 0x44];
    Link_1405895A0 tLink;                   // 0x48
};

struct SpriteList_140589C20
{
    Link_1405895A0 tHead;                   // 0x00

    __forceinline static Sprite_140589C20* FromLink(Link_1405895A0* pLink) { return reinterpret_cast<Sprite_140589C20*>(reinterpret_cast<char*>(pLink) - 0x48); }
    __forceinline bool empty() const { return tHead.pNext == &tHead; }
    __forceinline Sprite_140589C20* front() { return FromLink(tHead.pNext); }
    __forceinline Sprite_140589C20* back() { return FromLink(tHead.pPrev); }
    __forceinline void push_front(Sprite_140589C20* pSprite)
    {
        Link_1405895A0* pLink = &pSprite->tLink;
        Link_1405895A0* pNext = tHead.pNext;
        pLink->pPrev = pNext->pPrev;
        pLink->pNext = pNext;
        pNext->pPrev = pLink;
        pLink->pPrev->pNext = pLink;
    }
};
static __forceinline void Unlink_140589C20(Link_1405895A0* pLink)
{
    if (pLink->pNext)
    {
        pLink->pPrev->pNext = pLink->pNext;
        pLink->pNext->pPrev = pLink->pPrev;
    }
    pLink->pPrev = nullptr;
    pLink->pNext = nullptr;
}

struct SpriteCache_140589C20
{
    int nFormat;                            // 0x00
    char unk0x04[0x20 - 0x04];
    Texture_140589C20** pTextures;          // 0x20
    unsigned long long nTextures;           // 0x28
    char unk0x30[0x38 - 0x30];
    SpriteList_140589C20 tUsed;             // 0x38
    SpriteList_140589C20 tFree;             // 0x48
    unsigned int nGridWidth;                // 0x58
    unsigned int nGridHeight;               // 0x5C
};

struct Target_1405895A0
{
    int n00;                                // 0x00
    short n04;                              // 0x04
    char unk0x06[0x42 - 0x06];
    short n42;                              // 0x42
};

struct Node_1405895A0
{
    char unk0x00[0x08];
    int nType;                              // 0x08
    char unk0x0C[0x1C - 0x0C];
    bool bActive;                           // 0x1C
    char unk0x1D[0x20 - 0x1D];
    void* p20;                              // 0x20
    Target_1405895A0* pTarget;              // 0x28
    char unk0x30[0x38 - 0x30];
    void* p38;                              // 0x38
    char unk0x40[0x48 - 0x40];
    Link_1405895A0 tLink;                   // 0x48
};

struct Owner_1405895A0
{
    char unk0x00[0x48];
    Link_1405895A0 tList;                   // 0x48
};

// Empties a cell and moves it to the free list, a copy of the function at 0x1405895A0: with its body in the unit the caller
// knows which registers it keeps.
// 0x00000001405895A0
static __declspec(noinline) void sub_00000001405895A0(Owner_1405895A0* pOwner, Node_1405895A0* pNode, bool bKeep)
{
    if (!bKeep)
    {
        switch (pNode->nType)
        {
        case 1:
        case 4:
            pNode->pTarget->n00 = 0;
            break;
        case 2:
            pNode->pTarget->n42 = 0;
            break;
        case 3:
            pNode->pTarget->n04 = 0;
            break;
        }
    }

    pNode->p20 = nullptr;
    pNode->bActive = false;
    pNode->p38 = nullptr;

    Link_1405895A0* pLink = &pNode->tLink;
    if (pLink->pNext)
    {
        pLink->pPrev->pNext = pLink->pNext;
        pLink->pNext->pPrev = pLink->pPrev;
    }
    pLink->pPrev = nullptr;
    pLink->pNext = nullptr;

    Link_1405895A0* pHead = &pOwner->tList;
    pLink->pPrev = pHead->pPrev;
    pLink->pNext = pHead;
    pHead->pPrev = pLink;
    pLink->pPrev->pNext = pLink;
}

Texture_140589C20* sub_0000000140589340(void* pDevice, void* pFrame, unsigned int nWidth, unsigned int nHeight, bool bFormat);   // 0x0000000140589340
void sub_00000001405890D0(Texture_140589C20** ppTexture, void* pDevice, void* pFrame, void* pPixels, void* pUnused, int nX, int nY, unsigned int nWidth, unsigned int nHeight);   // 0x00000001405890D0
extern int g_0000000141DEF188;   // 0x0000000141DEF188

// Gives up the sprite that was used longest ago.
static __forceinline void EvictOldest_140589C20(SpriteCache_140589C20* pCache)
{
    if (!pCache->tUsed.empty())
        sub_00000001405895A0(reinterpret_cast<Owner_1405895A0*>(pCache), reinterpret_cast<Node_1405895A0*>(pCache->tUsed.back()), false);
}

static __forceinline Sprite_140589C20* Acquire_140589C20(SpriteCache_140589C20* pCache)
{
    if (pCache->tFree.empty())
        EvictOldest_140589C20(pCache);
    Sprite_140589C20* pSprite = pCache->tFree.front();
    if (pSprite->nLastUsedFrame == g_0000000141DEF188)
    {
        EvictOldest_140589C20(pCache);
        pSprite = pCache->tFree.back();
    }
    Unlink_140589C20(&pSprite->tLink);
    pCache->tUsed.push_front(pSprite);
    return pSprite;
}

static __forceinline Texture_140589C20** GetTexture_140589C20(void* pDevice, void* pFrame, SpriteCache_140589C20* pCache, unsigned int nTexture)
{
    if (nTexture >= pCache->nTextures)
        return nullptr;
    Texture_140589C20** ppTexture = &pCache->pTextures[nTexture];
    if (!*ppTexture)
        *ppTexture = sub_0000000140589340(pDevice, pFrame, pCache->nGridWidth, pCache->nGridHeight, pCache->nFormat == 4);
    return ppTexture;
}

// Puts a sprite's pixels into a free cell of the cache's textures, and gives back the cell.
// 0x0000000140589C20
Sprite_140589C20* sub_0000000140589C20(SpriteCache_140589C20* pCache, void* pDevice, void* pFrame, void* pPixels, void* pUnused, unsigned int nWidth, unsigned int nHeight)
{
    Sprite_140589C20* pSprite = Acquire_140589C20(pCache);
    Texture_140589C20** ppTexture = GetTexture_140589C20(pDevice, pFrame, pCache, pSprite->nTexture);
    // The size of the pixels is a parameter that the callee doesn't read and that this call doesn't set: 0 stands for it.
    sub_00000001405890D0(ppTexture, pDevice, pFrame, pPixels, nullptr, pSprite->nX, pSprite->nY, nWidth, nHeight);
    pSprite->nWidth = nWidth;
    pSprite->nHeight = nHeight;
    pSprite->p30 = (*ppTexture)->p18;
    pSprite->bActive = true;
    return pSprite;
}
