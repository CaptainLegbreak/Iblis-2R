// iblis: tls:exe
struct Vector3_1408D32A0
{
    float x, y, z;
};
struct Box_1408D32A0
{
    Vector3_1408D32A0 vMin;                           // 0x00
    Vector3_1408D32A0 vMax;                           // 0x0C
};
// A bound function: an object and the function to call on it.
struct Test_1408D32A0
{
    void* pObject;                          // 0x00
    bool (*pfnTest)(void* pObject, const Box_1408D32A0& tBox);   // 0x08

    Test_1408D32A0() : pObject(nullptr), pfnTest(nullptr) {}
    bool operator!=(const Test_1408D32A0& t) const { return pObject != t.pObject || pfnTest != t.pfnTest; }
    bool operator==(const Test_1408D32A0& t) const { return pObject == t.pObject && pfnTest == t.pfnTest; }
    bool operator()(const Box_1408D32A0& tBox) const { bool (*const pfn)(void*, const Box_1408D32A0&) = pfnTest;
        return pfn(pObject, tBox); }
};
// The number of a reader's class.
struct sub_0000000140E88A70_Value
{
    int nValue;

    bool operator==(const sub_0000000140E88A70_Value& t) const { return nValue == t.nValue; }
};
extern sub_0000000140E88A70_Value g_0000000141DCC0C4;   // 0x0000000141DCC0C4

struct Pages_1408D32A0;
struct Reader_1408D32A0
{
    virtual void Slot0();
    virtual sub_0000000140E88A70_Value GetClass() const;
    Box_1408D32A0 tBox;                     // 0x08

    bool IsA(const sub_0000000140E88A70_Value& t) const
    {
        const sub_0000000140E88A70_Value tMine = GetClass();
        return t == tMine;
    }
};
// One page of particles.
struct Page_1408D32A0
{
    char a00[0xC];
    int nParticles;                         // 0x0C
    int nVisible;                           // 0x10
    char a14[0xC];
    Box_1408D32A0 tBox;                     // 0x20
    bool bCulled;                           // 0x38
    char a39[7];
};
struct PageView_1408D32A0
{
    Page_1408D32A0* pData;                  // 0x00
    unsigned int nCount;                    // 0x08

    Page_1408D32A0* begin() const { return pData; }
    Page_1408D32A0* end() const { return pData + nCount; }
};
struct Pages_1408D32A0 : Reader_1408D32A0
{
    char a20[0x40];
    PageView_1408D32A0 tPages;                        // 0x60

    Page_1408D32A0* GetPage(unsigned int i) const { if (i >= tPages.nCount)
            return nullptr;
        return &tPages.pData[i]; }
};
struct Counts_1408D32A0
{
    int nParticles;                         // 0x00
    int nVisible;                           // 0x04
};
struct Draw_1408D32A0
{
    Counts_1408D32A0 tCounts;               // 0x00
    Reader_1408D32A0* pReader;              // 0x08
};
// The reader as one made of pages, or null.
inline Pages_1408D32A0* AsPages(Reader_1408D32A0* const& pReader)
{
    if (pReader == nullptr)
        return nullptr;
    const sub_0000000140E88A70_Value tClass = pReader->GetClass();
    return g_0000000141DCC0C4 == tClass ? static_cast<Pages_1408D32A0*>(pReader) : nullptr;
}
struct Culler_1408D32A0
{
    void* p00;                              // 0x00
    Test_1408D32A0 tTest;                   // 0x08

    static const Test_1408D32A0& None()
    {
        static Test_1408D32A0 s_tNone;
        return s_tNone;
    }
    bool IsCulled(const Box_1408D32A0& tBox) const { return tTest != None() && tTest(tBox); }
    bool Cull(Draw_1408D32A0* pDraw) const;
};

// Whether nothing of a draw is left to see. The whole of it is tested first; when it is made of pages each page is
// tested as well, and the counts are taken again from the pages still in view.
// 0x00000001408D32A0
bool Culler_1408D32A0::Cull(Draw_1408D32A0* pDraw) const
{
    if (!pDraw->pReader || pDraw->tCounts.nVisible == 0)
        return true;
    Pages_1408D32A0* const pPaged = AsPages(pDraw->pReader);
    if (tTest(pDraw->pReader->tBox))
        return true;
    if (pPaged != nullptr)
    {
    for (Page_1408D32A0& t : pPaged->tPages)
        t.bCulled = false;
    const unsigned int nPages = pPaged->tPages.nCount;
    if (nPages > 1)
    {
        for (unsigned int i = 0; i < nPages; ++i)
        {
            Page_1408D32A0& tPage = pPaged->tPages.pData[i];
            if (IsCulled(tPage.tBox))
                tPage.bCulled = true;
        }
    }
    if (const Pages_1408D32A0* const pAgain = AsPages(pDraw->pReader))
    {
        pDraw->tCounts = Counts_1408D32A0();
        const unsigned int nCount = pAgain->tPages.nCount;
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const Page_1408D32A0* const pPage = pAgain->GetPage(i);
            if (!pPage->bCulled)
            {
                pDraw->tCounts.nParticles += pPage->nParticles;
                pDraw->tCounts.nVisible += pPage->nVisible;
            }
        }
    }
    return pDraw->tCounts.nVisible == 0;
    }
    return false;
}
