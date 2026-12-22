struct Handler_140D12000
{
    virtual bool IsReady();
    virtual void Slot1();
    virtual void Run();
    char pad08[0x68];
    bool bForce;                        // 0x70
};

struct Item_140D12000
{
    char pad00[0x10];
    Handler_140D12000* pHandler;        // 0x10
    char pad18[0x78];
    bool bSkip;                         // 0x90
};

struct Owner_140D12000
{
    char pad000[0x188];
    Item_140D12000** ppItems;           // 0x188
    unsigned long long nItems;          // 0x190
    char pad198[0x08];
    bool bPending;                      // 0x1A0
    bool bQuiet;                        // 0x1A1
};

struct Object_1408241E0;
void sub_00000001408241E0(Object_1408241E0* pObject);   // 0x00000001408241E0
bool sub_00000001407CC450(int nValue);   // 0x00000001407CC450
void sub_0000000140D121D0(Owner_140D12000* pThis, void* pArg);   // 0x0000000140D121D0

// Flushes pending work: prepares each item's handler when needed, runs the ready ones, then passes on to 0x140D121D0.
// 0x0000000140D12000
void sub_0000000140D12000(Owner_140D12000* pThis, void* pArg)
{
    if (pThis->bPending)
    {
        Item_140D12000** ppEnd = pThis->ppItems + pThis->nItems;
        for (Item_140D12000** ppItem = pThis->ppItems; ppItem != ppEnd; ++ppItem)
        {
            if ((*ppItem)->pHandler)
            {
                if ((*ppItem)->pHandler->bForce || (!pThis->bQuiet && !(*ppItem)->bSkip))
                    sub_00000001408241E0(reinterpret_cast<Object_1408241E0*>((*ppItem)->pHandler));
                if ((*ppItem)->pHandler->IsReady())
                    (*ppItem)->pHandler->Run();
            }
        }
        sub_00000001407CC450(1);
        pThis->bPending = false;
    }
    sub_0000000140D121D0(pThis, pArg);
}
