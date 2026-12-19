// Unbinds the unordered-access views bound since the last flush: each bound slot is recorded as pending (unless a
// pending add or remove already names it) and cleared, then the range is set to null on the context.
struct ID3D11UnorderedAccessView;

struct ID3D11DeviceContext_140A495E0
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
    virtual void OMSetRenderTargetsAndUnorderedAccessViews(unsigned int NumRTVs, void* const* ppRenderTargetViews,
        void* pDepthStencilView, unsigned int UAVStartSlot, unsigned int NumUAVs,
        ID3D11UnorderedAccessView* const* ppUnorderedAccessViews, const unsigned int* pUAVInitialCounts);
};

struct UavSlot_140A495E0
{
    ID3D11UnorderedAccessView* pView;       // 0x00
    void* pResource;                        // 0x08
};

struct UavPending_140A495E0
{
    UavSlot_140A495E0 tSlot;                // 0x00
    unsigned int nSlot;                     // 0x10
};

inline UavPending_140A495E0* FindPending_140A495E0(UavPending_140A495E0* pFirst, UavPending_140A495E0* pLast, unsigned int nSlot)
{
    for (; pFirst != pLast; ++pFirst)
        if (pFirst->nSlot == nSlot)
            break;
    return pFirst;
}

struct UavState_140A495E0
{
    char pad000[0xC00];
    UavPending_140A495E0* pAdded;           // 0xC00
    UavPending_140A495E0* pRemoved;         // 0xC08
    unsigned int nAdded;                    // 0xC10
    unsigned int nRemoved;                  // 0xC14
    UavSlot_140A495E0 aSlots[64];           // 0xC18
    unsigned long long nBoundMask;          // 0x1018
    unsigned int nStart;                    // 0x1020
    unsigned int nCount;                    // 0x1024

    void SetSlot(unsigned int nSlot, const UavSlot_140A495E0& tSlot)
    {
        aSlots[nSlot] = tSlot;
        nBoundMask = ((unsigned long long)(aSlots[nSlot].pView != nullptr) << nSlot) | (nBoundMask & ~(1ull << nSlot));
    }

    void Unbind(ID3D11DeviceContext_140A495E0* pContext);
};

// 0x0000000140A495E0
void UavState_140A495E0::Unbind(ID3D11DeviceContext_140A495E0* pContext)
{
    if (!nCount)
        return;
    for (unsigned int i = 0; i < nCount; ++i)
    {
        const unsigned int nSlot = nStart + i;
        UavSlot_140A495E0* pSlot = &aSlots[nSlot];
        if (!pSlot->pView)
            continue;
        UavPending_140A495E0* pAddedEnd = pAdded + nAdded;
        if (FindPending_140A495E0(pAdded, pAddedEnd, nSlot) == pAddedEnd)
        {
            UavPending_140A495E0* pRemovedEnd = pRemoved + nRemoved;
            if (FindPending_140A495E0(pRemoved, pRemovedEnd, nSlot) == pRemovedEnd)
            {
                *pAddedEnd = UavPending_140A495E0{ *pSlot, nSlot };
                ++nAdded;
            }
        }
        pSlot->pView = nullptr;
        SetSlot(nSlot, *pSlot);
    }
    ID3D11UnorderedAccessView* aNull[64] = {};
    pContext->OMSetRenderTargetsAndUnorderedAccessViews(0xFFFFFFFF, nullptr, nullptr, nStart, nCount, aNull, nullptr);
    nStart = 0;
    nCount = 0;
}
