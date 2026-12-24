#include <atomic>
struct Registry_1407B78F0;
void sub_00000001407B78F0(Registry_1407B78F0* pRegistry, unsigned int nEntity);   // 0x00000001407B78F0
void sub_00000001404EDD80(Registry_1407B78F0* pRegistry, unsigned int nEntity);   // 0x00000001404EDD80

struct Info_140894C60
{
    char pad00[0xC0];
    bool bDirty;                    // 0xC0
};

struct Item_140894C60
{
    Info_140894C60* pInfo;          // 0x00
};

struct State_140894C60
{
    char pad00[0xC8];
    std::atomic<unsigned char> nPhase;           // 0xC8
};

struct Source_140894BC0
{
    char pad000[0x20];
    State_140894C60* pState;   // 0x20
    char pad028[0x310 - 0x28];
    Item_140894C60** ppItems;       // 0x310
    unsigned long long nItems;      // 0x318

    bool IsReady() const { const State_140894C60* p = pState; __assume(p != nullptr); return p->nPhase == 4; }
};

struct Output_140894BC0;
void sub_0000000140894BC0(Output_140894BC0* pOut, Source_140894BC0* pSource, int nMode, void* pContext);   // 0x0000000140894BC0

// 0x0000000140894C60
void sub_0000000140894C60(Registry_1407B78F0* pRegistry, unsigned int nEntity, Source_140894BC0** ppScene, void* pContext)
{
    sub_0000000140894BC0((Output_140894BC0*)pContext, *ppScene, nEntity, (void*)pRegistry);
    Source_140894BC0* pScene = *ppScene;
    while (!pScene->IsReady())
    {
    }
    Item_140894C60** ppEnd = pScene->ppItems + pScene->nItems;
    for (Item_140894C60** ppItem = pScene->ppItems; ppItem != ppEnd; ++ppItem)
    {
        if ((*ppItem)->pInfo->bDirty)
        {
            sub_00000001407B78F0(pRegistry, nEntity);
            sub_00000001404EDD80(pRegistry, nEntity);
            return;
        }
    }
}
