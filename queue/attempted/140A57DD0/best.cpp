// Unbinds every dirty slot run of the compute stage (bindings cleared, then bound as nulls through the stage
// binder, inlined here with this queue's upload functions) and clears the dirty mask.
// The stage binder: (key stage 0x7000000, context slots 71 and 124): each binding's buffer is uploaded first (its static buffer when it
// has no CPU copy), then set through the stage's SetConstantBuffers; with the 11.1 context the bindings' first-constant and
// constant-count ranges are uploaded into the shared buffer and set through the stage's SetConstantBuffers1.
struct ID3D11Buffer_140A57DD0;

struct UploadBuffer_140A57DD0
{
    char unk0x00[0x08];
    ID3D11Buffer_140A57DD0* pStatic;            // 0x08
    char unk0x10[0x18 - 0x10];
    char* pData;                                // 0x18
};

struct ID3D11DeviceContext_140A57DD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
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
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void SetConstantBuffers(unsigned int nStartSlot, unsigned int nNumBuffers, ID3D11Buffer_140A57DD0* const* ppBuffers);   // slot 71
};

struct ID3D11DeviceContext1_140A57DD0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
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
    virtual void Slot68();
    virtual void Slot69();
    virtual void Slot70();
    virtual void Slot71();
    virtual void Slot72();
    virtual void Slot73();
    virtual void Slot74();
    virtual void Slot75();
    virtual void Slot76();
    virtual void Slot77();
    virtual void Slot78();
    virtual void Slot79();
    virtual void Slot80();
    virtual void Slot81();
    virtual void Slot82();
    virtual void Slot83();
    virtual void Slot84();
    virtual void Slot85();
    virtual void Slot86();
    virtual void Slot87();
    virtual void Slot88();
    virtual void Slot89();
    virtual void Slot90();
    virtual void Slot91();
    virtual void Slot92();
    virtual void Slot93();
    virtual void Slot94();
    virtual void Slot95();
    virtual void Slot96();
    virtual void Slot97();
    virtual void Slot98();
    virtual void Slot99();
    virtual void Slot100();
    virtual void Slot101();
    virtual void Slot102();
    virtual void Slot103();
    virtual void Slot104();
    virtual void Slot105();
    virtual void Slot106();
    virtual void Slot107();
    virtual void Slot108();
    virtual void Slot109();
    virtual void Slot110();
    virtual void Slot111();
    virtual void Slot112();
    virtual void Slot113();
    virtual void Slot114();
    virtual void Slot115();
    virtual void Slot116();
    virtual void Slot117();
    virtual void Slot118();
    virtual void Slot119();
    virtual void Slot120();
    virtual void Slot121();
    virtual void Slot122();
    virtual void Slot123();
    virtual void SetConstantBuffers1(unsigned int nStartSlot, unsigned int nNumBuffers, ID3D11Buffer_140A57DD0* const* ppBuffers,
        const unsigned int* pFirstConstant, const unsigned int* pNumConstants);   // slot 124
};

struct CmdQueue_140A57DD0
{
    char unk0x00[0x20];
    ID3D11DeviceContext_140A57DD0* pContext;    // 0x20
    ID3D11DeviceContext1_140A57DD0* pContext1;  // 0x28

    ID3D11Buffer_140A57DD0* Upload(UploadBuffer_140A57DD0* pBuffer, unsigned int nSlot, unsigned int nOffset, unsigned int nSize);   // 0x0000000140A56E30
    ID3D11Buffer_140A57DD0* sub_0000000140A57060(UploadBuffer_140A57DD0* pBuffer, unsigned int nKey, unsigned int nOffset, unsigned int nSize);   // 0x0000000140A57060
};

struct Binding_140A57DD0
{
    UploadBuffer_140A57DD0* pBuffer;            // 0x00
    unsigned int nOffset;                       // 0x08: in 16-byte constants
    unsigned int nSize;                         // 0x0C: in 16-byte constants
};

template <void (ID3D11DeviceContext_140A57DD0::*pfnSet)(unsigned int, unsigned int, ID3D11Buffer_140A57DD0* const*),
          void (ID3D11DeviceContext1_140A57DD0::*pfnSet1)(unsigned int, unsigned int, ID3D11Buffer_140A57DD0* const*, const unsigned int*, const unsigned int*)>
inline void SetConstantBuffers_140A57DD0(const bool* pUse11_1, CmdQueue_140A57DD0* pQueue, unsigned int nStartSlot, unsigned int nCount, const Binding_140A57DD0* pBindings)
{
    if (!*pUse11_1)
    {
        ID3D11Buffer_140A57DD0* apBuffers[14];
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const Binding_140A57DD0& tBinding = pBindings[i];
            ID3D11Buffer_140A57DD0* pResult = nullptr;
            if (UploadBuffer_140A57DD0* pBuffer = tBinding.pBuffer)
            {
                pResult = pBuffer->pStatic;
                if (pBuffer->pData)
                {
                    unsigned int nSize = tBinding.nSize << 4;
                    unsigned int nKey = ((nSize | 0x7000000) >> 4) | ((nStartSlot + i) << 16);
                    pResult = pQueue->sub_0000000140A57060(pBuffer, nKey, tBinding.nOffset << 4, nSize);
                }
            }
            apBuffers[i] = pResult;
        }
        (pQueue->pContext->*pfnSet)(nStartSlot, nCount, apBuffers);
    }
    else
    {
        ID3D11Buffer_140A57DD0* apBuffers[14];
        unsigned int anFirst[14];
        unsigned int anCount[14];
        for (unsigned int i = 0; i < nCount; ++i)
        {
            const Binding_140A57DD0& tBinding = pBindings[i];
            apBuffers[i] = pQueue->Upload(tBinding.pBuffer, 4, tBinding.nOffset << 4, tBinding.nSize << 4);
            anFirst[i] = tBinding.nOffset;
            anCount[i] = tBinding.nSize;
        }
        (pQueue->pContext1->*pfnSet1)(nStartSlot, nCount, apBuffers, anFirst, anCount);
    }
}

#include <intrin.h>

// The compute stage's bindings: a dirty mask over 14 slots.
struct BindingState_140A57DD0
{
    bool bUse11_1;                              // 0x000
    char unk0x001[0x160 - 0x001];
    Binding_140A57DD0 aBindings[14];            // 0x160
    unsigned long long nDirty;                  // 0x240

    void Flush(CmdQueue_140A57DD0* pQueue);
};

// 0x0000000140A57DD0
void BindingState_140A57DD0::Flush(CmdQueue_140A57DD0* pQueue)
{
    unsigned long long nMask = nDirty;
    if (!nMask)
        return;
    unsigned long nLast;
    unsigned long nFirst;
    _BitScanReverse64(&nLast, nMask);
    _BitScanForward64(&nFirst, nMask);
    for (unsigned int i = nFirst; i <= nLast;)
    {
        unsigned long long nBits = nDirty;
        unsigned long nRun;
        if (nBits & (1ull << i))
        {
            _BitScanForward64(&nRun, ~nBits >> i);
            for (unsigned int j = i; j < i + nRun; ++j)
                aBindings[j] = {};
            SetConstantBuffers_140A57DD0<&ID3D11DeviceContext_140A57DD0::SetConstantBuffers, &ID3D11DeviceContext1_140A57DD0::SetConstantBuffers1>(
                &bUse11_1, pQueue, i, nRun, &aBindings[i]);
        }
        else
        {
            _BitScanForward64(&nRun, nBits >> i);
        }
        i += nRun;
    }
    nDirty = 0;
}
