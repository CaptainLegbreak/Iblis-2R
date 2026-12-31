#include <atomic>
extern "C" long _InterlockedExchangeAdd(long volatile* pAddend, long nValue);
extern "C" long _InterlockedIncrement(long volatile* pAddend);
#pragma intrinsic(_InterlockedExchangeAdd)
#pragma intrinsic(_InterlockedIncrement)

typedef void (*Free_00000001405A5060)(void* pMemory, int nFlags);
extern Free_00000001405A5060 g_0000000141CF8068;   // 0x0000000141CF8068
void sub_0000000140771F10(void* pMemory, int nFlags);   // 0x0000000140771F10
// iblis: differs called the way the free hook is called, with the memory and the flags, since it stands in for the hook
void sub_0000000140EDD590(char* pBuffer, void* pData);   // 0x0000000140EDD590

// What the samplers read: a counted object with its data and how that is laid out.
struct Data_140EFDF10
{
    virtual void Destroy(int nFlags);
    long nRefs;                             // 0x08
    char a0C[0x1A0 - 0x0C];
    void* pItems;                           // 0x1A0
    unsigned int nItems;                    // 0x1A8
    char a1AC[0x1C8 - 0x1AC];
    int nMode;                              // 0x1C8

    bool HasItems() const { return pItems && nItems != 0; }
    bool IsPlain(bool bByDefault) const
    {
        const int n = nMode;
        return n == 0 ? bByDefault : n == 1;
    }
};
struct DataRef_140EFDF10
{
    Data_140EFDF10* p;                      // 0x00

    DataRef_140EFDF10(Data_140EFDF10* pNew) : p(pNew)
    {
        if (p)
            _InterlockedIncrement(&p->nRefs);
    }
    ~DataRef_140EFDF10()
    {
        Data_140EFDF10* const pOld = p;
        if (pOld && _InterlockedExchangeAdd(&pOld->nRefs, -1) == 1)
        {
            pOld->Destroy(0);
            if (g_0000000141CF8068)
                g_0000000141CF8068(pOld, 0);
            else
                sub_0000000140771F10(pOld, 0);
        }
    }
};
struct Settings_140EFDF10
{
    char a00[0x8A];
    bool bEnabled;                          // 0x8A
    bool bByDefault;                        // 0x8B
};
struct Context_140EFDF10
{
    char a00[0x10];
    Settings_140EFDF10* pSettings;          // 0x10
    char a18[0x38 - 0x18];
    Data_140EFDF10* pData;                  // 0x38

    bool IsOn() const
    {
        if (!pSettings->bEnabled || !pData)
            return false;
        return pData->IsPlain(pSettings->bByDefault);
    }
};
struct Source_140EFDF10
{
    char a00[0x10];
    Context_140EFDF10* pContext;            // 0x10
};

struct D2HandleStrc
{
    void* pValue;                           // 0x00
    D2HandleStrc(void* pValue);   // 0x0000000140E8B8A0
};
struct D2OwnerStrc
{
    void* pValue;                           // 0x00
    D2HandleStrc GetHandle() const;   // 0x0000000140EFE090
};
typedef D2HandleStrc (D2OwnerStrc::*GetHandleFunction)() const;

// The pages of an evaluation, kept last to first behind the place where the one in work stands.
struct Page_140EFDF10
{
    char a00[0x74];
    // Changed with lock xadd: 0x140EC8E10, called below with this page, does it at 0x140EC9057.
    std::atomic<unsigned int> nCount;       // 0x74
};
struct Evaluator_140EFDF10
{
    char a000[0xA8];
    void* pCallbackObject;                  // 0xA8
    GetHandleFunction pCallback;            // 0xB0
    char a0B8[0x148 - 0xB8];
    Page_140EFDF10 tPage;                   // 0x148
    unsigned int n1C0;                      // 0x1C0
    unsigned int nPage;                     // 0x1C4

    Page_140EFDF10* GetPage() { return &tPage - nPage; }
    void SetCallback(void* pObject, GetHandleFunction p) { pCallback = p; pCallbackObject = pObject; }
};
void sub_0000000140EC8E10(Evaluator_140EFDF10* pEvaluator, Page_140EFDF10* pPage, bool bOn);   // 0x0000000140EC8E10

struct Owner_140EFDF10
{
    char a00[0x60];
    Source_140EFDF10* pSource;              // 0x60
    Evaluator_140EFDF10* pEvaluator;        // 0x68
    bool bRun;                              // 0x70
};

// Fills a local 64-byte buffer from the owner's source, then runs the evaluation on its page, with the source's data at hand while it lasts.
// 0x0000000140EFDF10
void sub_0000000140EFDF10(Owner_140EFDF10* pOwner)
{
    char aBuffer[0x40];
    sub_0000000140EDD590(aBuffer, pOwner->pSource->pContext);
    if (pOwner->pEvaluator->GetPage()->nCount == 0)
        return;
    Page_140EFDF10* const pPage = pOwner->pEvaluator->GetPage();
    if (!pOwner->bRun)
        return;
    const DataRef_140EFDF10 tData(pOwner->pSource->pContext->pData);
    const bool bHas = pOwner->pSource->pContext->pData->HasItems();
    if (bHas)
        pOwner->pEvaluator->SetCallback((void*)&tData, &D2OwnerStrc::GetHandle);
    else
        pOwner->pEvaluator->SetCallback(nullptr, nullptr);
    const bool bOn = bHas && pOwner->pSource->pContext->IsOn();
    sub_0000000140EC8E10(pOwner->pEvaluator, pPage, bOn);
}
