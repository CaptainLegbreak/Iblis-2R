#include <intrin.h>
#pragma intrinsic(_BitScanForward64)
#pragma intrinsic(_BitScanReverse64)

struct Slot_140A4B130
{
    void* pResource;                        // 0x00
    unsigned long long nExtra;              // 0x08
};

struct SavedSlot_140A4B130
{
    Slot_140A4B130 tSlot;                   // 0x00
    unsigned int nSlot;                     // 0x10
};

struct Device_140A4B130;
struct DeviceVtbl_140A4B130
{
    void* apSlots[68];
    void (*pfnSetSlots)(Device_140A4B130* pThis, unsigned int nStart, unsigned int nCount, Slot_140A4B130* pSlots, void* pExtra);   // 0x220
};
struct Device_140A4B130
{
    DeviceVtbl_140A4B130* pVtbl;
};

struct BoundRange_140A4B130
{
    unsigned int nFirst;
    unsigned int nCount;
};

struct SlotCache_140A4B130
{
    char unk0x000[0xC00];
    SavedSlot_140A4B130* pSaved;            // 0xC00
    SavedSlot_140A4B130* pKept;             // 0xC08
    unsigned int nSaved;                    // 0xC10
    unsigned int nKept;                     // 0xC14
    Slot_140A4B130 aSlots[64];              // 0xC18
    unsigned long long nBoundMask;          // 0x1018
    BoundRange_140A4B130 tRange;            // 0x1020

    void Save(unsigned int nSlot);
    void Set(unsigned int nSlot, const Slot_140A4B130& tSlot, Device_140A4B130* pDevice);
    void Unbind(Device_140A4B130* pDevice, unsigned long long nMask);
};

inline SavedSlot_140A4B130* FindSlot_140A4B130(SavedSlot_140A4B130* pBegin, SavedSlot_140A4B130* pEnd, unsigned int nSlot)
{
    for (; pBegin != pEnd; ++pBegin)
    {
        if (pBegin->nSlot == nSlot)
            break;
    }
    return pBegin;
}

inline void SlotCache_140A4B130::Save(unsigned int nSlot)
{
    SavedSlot_140A4B130* pEnd = pSaved + nSaved;
    if (FindSlot_140A4B130(pSaved, pEnd, nSlot) != pEnd)
        return;
    SavedSlot_140A4B130* pKeptEnd = pKept + nKept;
    if (FindSlot_140A4B130(pKept, pKeptEnd, nSlot) != pKeptEnd)
        return;
    SavedSlot_140A4B130 tEntry;
    tEntry.tSlot = aSlots[nSlot];
    tEntry.nSlot = nSlot;
    *pEnd = tEntry;
    ++nSaved;
}

inline void SlotCache_140A4B130::Set(unsigned int nSlot, const Slot_140A4B130& tSlot, Device_140A4B130* pDevice)
{
    aSlots[nSlot] = tSlot;
    nBoundMask = (nBoundMask & ~(1ull << nSlot)) | ((unsigned long long)(aSlots[nSlot].pResource != nullptr) << nSlot);
    pDevice->pVtbl->pfnSetSlots(pDevice, nSlot, 1, &aSlots[nSlot], nullptr);
}

// Unbinds every bound slot in nMask on the device, remembering each slot's previous binding first, then
// recomputes the bound range.
// 0x0000000140A4B130
void SlotCache_140A4B130::Unbind(Device_140A4B130* pDevice, unsigned long long nMask)
{
    unsigned long long nBits = nMask & nBoundMask;
    if (!nBits)
        return;

    for (unsigned int i = 0; i < tRange.nCount; ++i)
    {
        unsigned int nSlot = tRange.nFirst + i;
        if (!(nBits & (1ull << nSlot)))
            continue;
        Save(nSlot);
        Slot_140A4B130& tSlot = aSlots[nSlot];
        tSlot.pResource = nullptr;
        Set(nSlot, tSlot, pDevice);
    }

    unsigned long long nNow = nBoundMask;
    tRange = BoundRange_140A4B130();
    unsigned long nIndex;
    tRange.nFirst = _BitScanForward64(&nIndex, nNow) ? nIndex : 0;
    unsigned long nLast;
    if (_BitScanReverse64(&nLast, nNow))
        tRange.nCount = nLast - tRange.nFirst + 1;
}
