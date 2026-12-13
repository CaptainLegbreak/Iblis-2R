struct Handler_140AE2410
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual bool Handle(int nId);   // 0x40
};

struct Entry_140AE2410
{
    unsigned char aUnknown00[0x20];
    Handler_140AE2410 tHandler;   // 0x20
};

void* sub_0000000140ACF530(int* pnIndex);   // 0x0000000140ACF530

inline bool TryHandle(int nId)
{
    int nError = 0;
    Entry_140AE2410* pEntry = static_cast<Entry_140AE2410*>(sub_0000000140ACF530(&nError));
    Handler_140AE2410* pHandler = pEntry ? &pEntry->tHandler : nullptr;
    if (nError > 0)
        return false;
    return pHandler->Handle(nId);
}

// Looks up the current entry and lets its handler take the id; false when the lookup reported an error.
// 0x0000000140AE2410
int sub_0000000140AE2410(void* pContext, int nId)
{
    return TryHandle(nId);
}
