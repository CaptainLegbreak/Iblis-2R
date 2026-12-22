struct Pool_140536100;
struct Registry_140536100
{
    Pool_140536100& Assure();   // 0x0000000140536100
};

// The component: two scales and a timer.
struct Component_140565340
{
    float fScaleX;                          // 0x00
    char unk0x04[0x08 - 0x04];
    float fScaleY;                          // 0x08
    char unk0x0C[0x18 - 0x0C];
    int nTimer;                             // 0x18
    char unk0x1C[0x2C - 0x1C];
};

// The component's storage as this function reads it: the sparse pages and the dense values.
struct Pool_140565340
{
    char unk0x00[0x08];
    unsigned int** ppPages;                 // 0x08
    unsigned int** ppPagesEnd;              // 0x10
    char unk0x18[0x38 - 0x18];
    Component_140565340* pValues;           // 0x38

    __forceinline bool Contains(unsigned int nEntity)
    {
        unsigned long long nPage = (nEntity >> 8) & 0xFFF;
        return nPage < (unsigned long long)(ppPagesEnd - ppPages) && ppPages[nPage]
            && (ppPages[nPage][nEntity & 0xFF] & 0xFFFFF) != 0xFFFFF;
    }
    __forceinline unsigned long long Index(unsigned int nEntity)
    {
        return ppPages[(nEntity >> 8) & 0xFFF][nEntity & 0xFF];
    }
    __forceinline Component_140565340* TryGet(unsigned int nEntity)
    {
        return Contains(nEntity) ? &pValues[Index(nEntity)] : nullptr;
    }
};

__forceinline void SetScale_140565340(Component_140565340* pComponent, float fScale)
{
    pComponent->fScaleX = fScale;
    pComponent->fScaleY = fScale;
    pComponent->nTimer = 0;
}

// Sets the entity's scale from its size class: 1/4, 1/2 or 3/4 for classes 0 to 2, full for class 5.
// 0x0000000140565340
void sub_0000000140565340(void* pUnused, unsigned int nEntity, Registry_140536100** ppRegistry, int nClass)
{
    Pool_140565340* pPool = (Pool_140565340*)&(*ppRegistry)->Assure();
    Component_140565340* pComponent = pPool->TryGet(nEntity);
    if (!pComponent)
        return;
    if (nClass == 5)
    {
        SetScale_140565340(pComponent, 1.0f);
        return;
    }
    switch (nClass)
    {
    case 0:
        SetScale_140565340(pComponent, 0.25f);
        break;
    case 1:
        SetScale_140565340(pComponent, 0.5f);
        break;
    case 2:
        SetScale_140565340(pComponent, 0.75f);
        break;
    }
}
