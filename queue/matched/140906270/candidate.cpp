#include <atomic>
struct Registry_140828A30;
void sub_0000000140828A30(Registry_140828A30* pRegistry, unsigned int nEntity);   // 0x0000000140828A30
void sub_000000014055C6D0(Registry_140828A30* pRegistry, unsigned int nEntity);   // 0x000000014055C6D0

struct Info_140906270
{
    char pad00[0xC0];
    bool bDirty;                    // 0xC0
};

struct Item_140906270
{
    Info_140906270* pInfo;          // 0x00
};

struct State_140906270
{
    char pad00[0xC8];
    std::atomic<unsigned char> nPhase;           // 0xC8
};

struct Source_1409061D0
{
    char pad000[0x20];
    State_140906270* pState;   // 0x20
    char pad028[0x310 - 0x28];
    Item_140906270** ppItems;       // 0x310
    unsigned long long nItems;      // 0x318

    bool IsReady() const { const State_140906270* p = pState; __assume(p != nullptr); return p->nPhase == 4; }
};

struct Output_1409061D0;
void sub_00000001409061D0(Output_1409061D0* pOut, Source_1409061D0* pSource, int nMode, void* pContext);   // 0x00000001409061D0

// 0x0000000140906270
void sub_0000000140906270(Registry_140828A30* pRegistry, unsigned int nEntity, Source_1409061D0** ppScene, void* pContext)
{
    sub_00000001409061D0((Output_1409061D0*)pContext, *ppScene, nEntity, (void*)pRegistry);
    Source_1409061D0* pScene = *ppScene;
    while (!pScene->IsReady())
    {
    }
    Item_140906270** ppEnd = pScene->ppItems + pScene->nItems;
    for (Item_140906270** ppItem = pScene->ppItems; ppItem != ppEnd; ++ppItem)
    {
        if ((*ppItem)->pInfo->bDirty)
        {
            sub_0000000140828A30(pRegistry, nEntity);
            sub_000000014055C6D0(pRegistry, nEntity);
            return;
        }
    }
}
