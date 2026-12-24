#include <malloc.h>

struct ID3D12Resource_1409C5EB0;

struct D3D12_RESOURCE_TRANSITION_BARRIER_1409C5EB0
{
    ID3D12Resource_1409C5EB0* pResource;    // 0x08
    unsigned int Subresource;               // 0x10
    unsigned int StateBefore;               // 0x14
    unsigned int StateAfter;                // 0x18
};

struct D3D12_RESOURCE_ALIASING_BARRIER_1409C5EB0
{
    ID3D12Resource_1409C5EB0* pResourceBefore;  // 0x08
    ID3D12Resource_1409C5EB0* pResourceAfter;   // 0x10
};

struct D3D12_RESOURCE_UAV_BARRIER_1409C5EB0
{
    ID3D12Resource_1409C5EB0* pResource;    // 0x08
};

struct D3D12_RESOURCE_BARRIER_1409C5EB0
{
    int Type;                               // 0x00
    int Flags;                              // 0x04
    union
    {
        D3D12_RESOURCE_TRANSITION_BARRIER_1409C5EB0 Transition;
        D3D12_RESOURCE_ALIASING_BARRIER_1409C5EB0 Aliasing;
        D3D12_RESOURCE_UAV_BARRIER_1409C5EB0 UAV;
    };
};

struct ID3D12GraphicsCommandList_1409C5EB0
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
    virtual void ResourceBarrier(unsigned int nBarriers, const D3D12_RESOURCE_BARRIER_1409C5EB0* pBarriers);
};

struct Buffer_1409C5EB0
{
    void* unk0x00;                          // 0x00
    ID3D12Resource_1409C5EB0* pResource;    // 0x08
};

struct Texture_1409C5EB0
{
    void* unk0x00;                          // 0x00
    ID3D12Resource_1409C5EB0* pResource;    // 0x08
    char unk0x10[0x14 - 0x10];
    unsigned int nFormatFlags;              // 0x14
};

struct TextureView_1409C5EB0
{
    char unk0x00[0x18];
    ID3D12Resource_1409C5EB0* pResource;    // 0x18
    char unk0x20[0x24 - 0x20];
    unsigned int nFormatFlags;              // 0x24
    char unk0x28[0x2C - 0x28];
    unsigned int nSubresource;              // 0x2C
};

struct PendingBarrier_1409C5EB0
{
    void* pObject;                          // 0x00
    Buffer_1409C5EB0* pAfterObject;         // 0x08
    unsigned char nType;                    // 0x10
    unsigned char nStateBefore;             // 0x11
    unsigned char nStateAfter;              // 0x12
    unsigned int nSubresource;              // 0x14
};

struct PendingList_1409C5EB0
{
    PendingBarrier_1409C5EB0* pData;    // 0x00
    unsigned long long nSize;           // 0x08

    PendingBarrier_1409C5EB0* begin() { return pData; }
    PendingBarrier_1409C5EB0* end() { return pData + nSize; }
    unsigned long long size() const { return nSize; }
    void clear() { nSize = 0; }
};

struct BarrierBatch_1409C5EB0
{
    char unk0x00[0x30];
    ID3D12GraphicsCommandList_1409C5EB0* pCommandList;  // 0x30
    PendingList_1409C5EB0 tPending;                     // 0x38
};

extern unsigned int g_000000014158E968[];   // 0x000000014158E968
extern unsigned int g_000000014158EAF0[];   // 0x000000014158EAF0
extern const unsigned int g_0000000141590210[];   // 0x0000000141590210

// Returns the flag bit for the given usage; usage 9 picks 0x10 or 4 from the kind's table flags, and unknown usages give 0.
// 0x00000001409AD8D0
static __declspec(noinline) unsigned int sub_00000001409AD8D0(unsigned char nKind, unsigned char nUsage)
{
    switch (nUsage)
    {
    case 0:
        return 0;
    case 1:
        return 0x80;
    case 2:
        return 0xA0;
    case 3:
        return 0x40;
    case 4:
        return 0x60;
    case 5:
        return 0xC0;
    case 6:
        return 0xE0;
    case 8:
        return 8;
    case 7:
        return 0x20;
    case 9:
        return (g_0000000141590210[nKind] & 0x20) ? 0x10 : 4;
    case 11:
        return 0x400;
    case 12:
        return 0x800;
    case 13:
        return 0x1000;
    case 14:
        return 0x2000;
    }
    return 0;
}

inline void SetTransitionBarrier(D3D12_RESOURCE_BARRIER_1409C5EB0* pBarrier, ID3D12Resource_1409C5EB0* pResource, unsigned int nStateBefore, unsigned int nStateAfter, unsigned int nSubresource, int nFlags)
{
    pBarrier->Type = 0;
    pBarrier->Flags = nFlags;
    pBarrier->Transition.pResource = pResource;
    pBarrier->Transition.Subresource = nSubresource;
    pBarrier->Transition.StateBefore = nStateBefore;
    pBarrier->Transition.StateAfter = nStateAfter;
}

inline void SetAliasingBarrier(D3D12_RESOURCE_BARRIER_1409C5EB0* pBarrier, ID3D12Resource_1409C5EB0* pBefore, ID3D12Resource_1409C5EB0* pAfter)
{
    pBarrier->Type = 1;
    pBarrier->Flags = 0;
    pBarrier->Aliasing.pResourceBefore = pBefore;
    pBarrier->Aliasing.pResourceAfter = pAfter;
}

inline void SetUAVBarrier(D3D12_RESOURCE_BARRIER_1409C5EB0* pBarrier, ID3D12Resource_1409C5EB0* pResource)
{
    pBarrier->Type = 2;
    pBarrier->Flags = 0;
    pBarrier->UAV.pResource = pResource;
}

inline ID3D12Resource_1409C5EB0* GetResource(Buffer_1409C5EB0* pBuffer)
{
    return pBuffer ? pBuffer->pResource : nullptr;
}

// Turns the pending barriers into D3D12 resource barriers on the stack, clears the list and records them all on the
// command list in one call.
// 0x00000001409C5EB0
void sub_00000001409C5EB0_FlushBarriers(BarrierBatch_1409C5EB0* pThis)
{
    D3D12_RESOURCE_BARRIER_1409C5EB0* pBarriers = (D3D12_RESOURCE_BARRIER_1409C5EB0*)_alloca(pThis->tPending.size() * sizeof(D3D12_RESOURCE_BARRIER_1409C5EB0));
    unsigned int nBarriers = 0;

    for (PendingBarrier_1409C5EB0& tPending : pThis->tPending)
    {
        PendingBarrier_1409C5EB0* pPending = &tPending;
        switch (pPending->nType)
        {
        case 0:
        case 1:
        case 2:
        {
            D3D12_RESOURCE_BARRIER_1409C5EB0* pBarrier = &pBarriers[nBarriers];
            SetTransitionBarrier(pBarrier, ((Buffer_1409C5EB0*)pPending->pObject)->pResource,
                g_000000014158EAF0[pPending->nStateBefore], g_000000014158EAF0[pPending->nStateAfter], 0xFFFFFFFF, g_000000014158E968[pPending->nType]);
            ++nBarriers;
            break;
        }
        case 4:
        case 5:
        case 6:
        {
            D3D12_RESOURCE_BARRIER_1409C5EB0* pBarrier = &pBarriers[nBarriers];
            Texture_1409C5EB0* pTexture = (Texture_1409C5EB0*)pPending->pObject;
            const unsigned char nKind = (unsigned char)(pTexture->nFormatFlags >> 4);
            SetTransitionBarrier(pBarrier, pTexture->pResource, sub_00000001409AD8D0(nKind, pPending->nStateBefore),
                sub_00000001409AD8D0(nKind, pPending->nStateAfter), pPending->nSubresource, g_000000014158E968[pPending->nType]);
            ++nBarriers;
            break;
        }
        case 3:
        case 7:
            SetUAVBarrier(&pBarriers[nBarriers], GetResource((Buffer_1409C5EB0*)pPending->pObject));
            ++nBarriers;
            break;

        case 8:
        {
            D3D12_RESOURCE_BARRIER_1409C5EB0* pBarrier = &pBarriers[nBarriers];
            TextureView_1409C5EB0* pView = (TextureView_1409C5EB0*)pPending->pObject;
            const unsigned char nKind = (unsigned char)(pView->nFormatFlags >> 4);
            SetTransitionBarrier(pBarrier, pView->pResource, sub_00000001409AD8D0(nKind, pPending->nStateBefore),
                sub_00000001409AD8D0(nKind, pPending->nStateAfter), pView->nSubresource, 0);
            ++nBarriers;
            break;
        }
        case 9:
        case 10:
        case 11:
        case 12:
            SetAliasingBarrier(&pBarriers[nBarriers], GetResource((Buffer_1409C5EB0*)pPending->pObject), GetResource(pPending->pAfterObject));
            ++nBarriers;
            break;
        }
    }

    ID3D12GraphicsCommandList_1409C5EB0* pCommandList = pThis->pCommandList;
    pThis->tPending.clear();
    pCommandList->ResourceBarrier(nBarriers, pBarriers);
}
