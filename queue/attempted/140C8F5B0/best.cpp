struct Handler_140C8F5B0
{
    virtual bool IsReady();
    virtual void Slot1();
    virtual void Run();
    char pad08[0x68];
    bool bForce;                        // 0x70
};

struct Item_140C8F5B0
{
    char pad00[0x10];
    Handler_140C8F5B0* pHandler;        // 0x10
    char pad18[0x78];
    bool bSkip;                         // 0x90
};

struct Owner_140C8F5B0
{
    char pad000[0x188];
    Item_140C8F5B0** ppItems;           // 0x188
    unsigned long long nItems;          // 0x190
    char pad198[0x08];
    bool bPending;                      // 0x1A0
    bool bQuiet;                        // 0x1A1
};

struct Object_1407B30C0;
void sub_00000001407B30C0(Object_1407B30C0* pObject);   // 0x00000001407B30C0
bool sub_000000014075B530(int nValue);   // 0x000000014075B530
void sub_0000000140C8F770(Owner_140C8F5B0* pThis, void* pArg);   // 0x0000000140C8F770

// Flushes pending work: prepares each item's handler when needed, runs the ready ones, then passes on to 0x140C8F770.
// 0x0000000140C8F5B0
void sub_0000000140C8F5B0(Owner_140C8F5B0* pThis, void* pArg)
{
    if (pThis->bPending)
    {
        Item_140C8F5B0** ppEnd = pThis->ppItems + pThis->nItems;
        for (Item_140C8F5B0** ppItem = pThis->ppItems; ppItem != ppEnd; ++ppItem)
        {
            if ((*ppItem)->pHandler)
            {
                if ((*ppItem)->pHandler->bForce || (!pThis->bQuiet && !(*ppItem)->bSkip))
                    sub_00000001407B30C0(reinterpret_cast<Object_1407B30C0*>((*ppItem)->pHandler));
                if ((*ppItem)->pHandler->IsReady())
                    (*ppItem)->pHandler->Run();
            }
        }
        sub_000000014075B530(1);
        pThis->bPending = false;
    }
    sub_0000000140C8F770(pThis, pArg);
}
