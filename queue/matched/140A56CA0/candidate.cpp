// Unbinds the compute unordered-access views bound since the last flush: each bound slot is recorded as pending
// (unless a pending add or remove already names it) and cleared, then the range is set to null on the context.
struct ID3D11UnorderedAccessView;

struct ID3D11DeviceContext_140A56CA0
{
    virtual long QueryInterface(void* riid, void** ppObject);
    virtual unsigned long AddRef();
    virtual unsigned long Release();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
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
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot40();
    virtual void Slot41();
    virtual void Slot42();
    virtual void Slot43();
    virtual void Slot44();
    virtual void Slot45();
    virtual void Slot46();
    virtual void Slot47();
    virtual void Slot48();
    virtual void Slot49();
    virtual void Slot50();
    virtual void Slot51();
    virtual void Slot52();
    virtual void Slot53();
    virtual void Slot54();
    virtual void Slot55();
    virtual void Slot56();
    virtual void Slot57();
    virtual void Slot58();
    virtual void Slot59();
    virtual void Slot60();
    virtual void Slot61();
    virtual void Slot62();
    virtual void Slot63();
    virtual void Slot64();
    virtual void Slot65();
    virtual void Slot66();
    virtual void Slot67();
    virtual void CSSetUnorderedAccessViews(unsigned int StartSlot, unsigned int NumUAVs,
        ID3D11UnorderedAccessView* const* ppUnorderedAccessViews, const unsigned int* pUAVInitialCounts);
};

struct UavSlot_140A56CA0
{
    ID3D11UnorderedAccessView* pView;       // 0x00
    void* pResource;                        // 0x08
};

struct UavPending_140A56CA0
{
    UavSlot_140A56CA0 tSlot;                // 0x00
    unsigned int nSlot;                     // 0x10
};

inline UavPending_140A56CA0* FindPending_140A56CA0(UavPending_140A56CA0* pFirst, UavPending_140A56CA0* pLast, unsigned int nSlot)
{
    for (; pFirst != pLast; ++pFirst)
        if (pFirst->nSlot == nSlot)
            break;
    return pFirst;
}

struct UavState_140A56CA0
{
    char pad000[0xC00];
    UavPending_140A56CA0* pAdded;           // 0xC00
    UavPending_140A56CA0* pRemoved;         // 0xC08
    unsigned int nAdded;                    // 0xC10
    unsigned int nRemoved;                  // 0xC14
    UavSlot_140A56CA0 aSlots[64];           // 0xC18
    unsigned long long nBoundMask;          // 0x1018
    unsigned int nStart;                    // 0x1020
    unsigned int nCount;                    // 0x1024

    void SetSlot(unsigned int nSlot, const UavSlot_140A56CA0& tSlot)
    {
        aSlots[nSlot] = tSlot;
        nBoundMask = ((unsigned long long)(aSlots[nSlot].pView != nullptr) << nSlot) | (nBoundMask & ~(1ull << nSlot));
    }

    void Unbind(ID3D11DeviceContext_140A56CA0* pContext);
};

// 0x0000000140A56CA0
void UavState_140A56CA0::Unbind(ID3D11DeviceContext_140A56CA0* pContext)
{
    if (!nCount)
        return;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const unsigned int nSlot = nStart + i;
        UavSlot_140A56CA0* pSlot = &aSlots[nSlot];
        if (!pSlot->pView)
            continue;
        UavPending_140A56CA0* pAddedEnd = pAdded + nAdded;
        if (FindPending_140A56CA0(pAdded, pAddedEnd, nSlot) == pAddedEnd)
        {
            UavPending_140A56CA0* pRemovedEnd = pRemoved + nRemoved;
            if (FindPending_140A56CA0(pRemoved, pRemovedEnd, nSlot) == pRemovedEnd)
            {
                *pAddedEnd = UavPending_140A56CA0{ *pSlot, nSlot };
                ++nAdded;
            }
        }
        pSlot->pView = nullptr;
        SetSlot(nSlot, *pSlot);
    }
    ID3D11UnorderedAccessView* aNull[64] = {};
    pContext->CSSetUnorderedAccessViews(nStart, nCount, aNull, nullptr);
    nStart = 0;
    nCount = 0;
}
