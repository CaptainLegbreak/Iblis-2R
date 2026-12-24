struct Vector2_140922E30
{
    float x;
    float y;
};

struct Size_140922E30
{
    int nWidth;
    int nHeight;

    explicit Size_140922E30(const Vector2_140922E30& v) : nWidth((int)v.x), nHeight((int)v.y) {}
    bool operator!=(const Size_140922E30& o) const { return nWidth != o.nWidth || nHeight != o.nHeight; }
};

struct Frame_140922E30
{
    void* p00;
    Vector2_140922E30* pSize;               // 0x08
};

struct Scene_140922E30
{
    Frame_140922E30* pFrame;                // 0x00
    char aPad08[0x68 - 8];
    void* pTarget;                          // 0x68
};

struct Settings_140922E30
{
    char aPad00[0x1C];
    int nLevels;                            // 0x1C
};

struct Bloom_140922E30
{
    virtual void Slot0();
    virtual void Create(const Settings_140922E30* pSettings, const Scene_140922E30* pScene);   // 0x08
    virtual void Slot2();
    virtual void Destroy();                 // 0x18

    char aPad08[0x38 - 8];
    int nLevels;                            // 0x38
    char aPad3C[0x68 - 0x3C];
    Size_140922E30 tSize;                   // 0x68
    char aPad70[0x560 - 0x70];
    void* pTarget;                          // 0x560

    void Update(const Settings_140922E30* pSettings, const Scene_140922E30* pScene);
    bool HasTarget(const Scene_140922E30* pScene) const
    {
        bool bResult = false;
        if (pScene->pTarget)
            bResult = pTarget != nullptr;
        else if (!pTarget)
            bResult = true;
        return bResult;
    }
};

void sub_0000000140921DF0(void* pObject);   // 0x0000000140921DF0
// iblis: differs this caller passes the object it works on
void sub_0000000140925030(Bloom_140922E30* pBloom, const Scene_140922E30* pScene);   // 0x0000000140925030
void sub_0000000140925430(Bloom_140922E30* pBloom, const Settings_140922E30* pSettings, const Scene_140922E30* pScene);   // 0x0000000140925430

// Rebuilds everything when the number of levels changed, else only the targets when the size or the target did.
// 0x0000000140922E30
void Bloom_140922E30::Update(const Settings_140922E30* pSettings, const Scene_140922E30* pScene)
{
    if (nLevels != pSettings->nLevels)
    {
        Destroy();
        Create(pSettings, pScene);
        return;
    }
    bool bChanged = HasTarget(pScene);
    bChanged |= tSize != Size_140922E30(*pScene->pFrame->pSize);
    if (bChanged && nLevels >= 1)
    {
        sub_0000000140921DF0(this);
        sub_0000000140925030(this, pScene);
        sub_0000000140925430(this, pSettings, pScene);
    }
}
