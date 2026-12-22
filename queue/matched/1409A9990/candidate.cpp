// 0x00000001409A9990  binds four resource views to the device context, trimming trailing empty slots,
// when the first parameter in the list has type 10.

struct Resource_1409A9990
{
    void* pUnknown00; // 0x00
    void* pUnknown08; // 0x08
    void* pView;      // 0x10
};

struct Parameter_1409A9990
{
    int nType;    // 0x00
    void* pValue; // 0x08
};

struct ParameterList_1409A9990
{
    void* aUnknown00[4];         // 0x00
    Parameter_1409A9990* pItems; // 0x20
    unsigned long long nCount;   // 0x28
};

struct Context_1409A9990
{
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot30();
    virtual void Slot31();
    virtual void SetViews(void* pTarget, unsigned int nStart, unsigned int nUnused, unsigned int nViews, void** ppViews);
};

struct Renderer_1409A9990
{
    void* pUnknown00;            // 0x00
    void* pUnknown08;            // 0x08
    Context_1409A9990* pContext; // 0x10
};

struct Binding_1409A9990
{
    void* aUnknown00[4];                  // 0x00
    ParameterList_1409A9990* pParameters; // 0x20
    void* pUnknown28;                     // 0x28
    void* pUnknown30;                     // 0x30
    Resource_1409A9990* apResources[4];   // 0x38

    void Apply(Renderer_1409A9990* pRenderer);
};

// 0x00000001409A9990
void Binding_1409A9990::Apply(Renderer_1409A9990* pRenderer)
{
    ParameterList_1409A9990* pList = pParameters;
    void* apViews[4] = {apResources[0]->pView, apResources[1]->pView, apResources[2]->pView, apResources[3]->pView};
    Context_1409A9990* pContext = pRenderer->pContext;
    if (pList->nCount > 0 && pList->pItems->nType == 10)
    {
        unsigned int nEmpty = 0;
        for (void** ppView = apViews; ppView != apViews + 4; ++ppView)
            nEmpty = *ppView ? 0 : nEmpty + 1;
        pContext->SetViews(pList->pItems->pValue, 0, 0, 4 - nEmpty, apViews);
    }
}
