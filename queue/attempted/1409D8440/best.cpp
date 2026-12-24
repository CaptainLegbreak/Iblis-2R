#include <intrin.h>
#pragma intrinsic(_BitScanForward64)
#pragma intrinsic(_BitScanReverse64)

struct Slot_1409D8440
{
    void* pResource;                        // 0x00
    unsigned long long nExtra;              // 0x08
};

struct SavedSlot_1409D8440
{
    Slot_1409D8440 tSlot;                   // 0x00
    unsigned int nSlot;                     // 0x10
};

struct Device_1409D8440;
struct DeviceVtbl_1409D8440
{
    void* apSlots[68];
    void (*pfnSetSlots)(Device_1409D8440* pThis, unsigned int nStart, unsigned int nCount, Slot_1409D8440* pSlots, void* pExtra);   // 0x220
};
struct Device_1409D8440
{
    DeviceVtbl_1409D8440* pVtbl;
};

struct BoundRange_1409D8440
{
    unsigned int nFirst;
    unsigned int nCount;
};

struct SlotCache_1409D8440
{
    char unk0x000[0xC00];
    SavedSlot_1409D8440* pSaved;            // 0xC00
    SavedSlot_1409D8440* pKept;             // 0xC08
    unsigned int nSaved;                    // 0xC10
    unsigned int nKept;                     // 0xC14
    Slot_1409D8440 aSlots[64];              // 0xC18
    unsigned long long nBoundMask;          // 0x1018
    BoundRange_1409D8440 tRange;            // 0x1020

    void Save(unsigned int nSlot);
    void Set(unsigned int nSlot, const Slot_1409D8440& tSlot, Device_1409D8440* pDevice);
    void Unbind(Device_1409D8440* pDevice, unsigned long long nMask);
};

inline SavedSlot_1409D8440* FindSlot_1409D8440(SavedSlot_1409D8440* pBegin, SavedSlot_1409D8440* pEnd, unsigned int nSlot)
{
    for (; pBegin != pEnd; ++pBegin)
    {
        if (pBegin->nSlot == nSlot)
            break;
    }
    return pBegin;
}

inline void SlotCache_1409D8440::Save(unsigned int nSlot)
{
    SavedSlot_1409D8440* pEnd = pSaved + nSaved;
    if (FindSlot_1409D8440(pSaved, pEnd, nSlot) != pEnd)
        return;
    SavedSlot_1409D8440* pKeptEnd = pKept + nKept;
    if (FindSlot_1409D8440(pKept, pKeptEnd, nSlot) != pKeptEnd)
        return;
    SavedSlot_1409D8440 tEntry;
    tEntry.tSlot = aSlots[nSlot];
    tEntry.nSlot = nSlot;
    *pEnd = tEntry;
    ++nSaved;
}

inline void SlotCache_1409D8440::Set(unsigned int nSlot, const Slot_1409D8440& tSlot, Device_1409D8440* pDevice)
{
    aSlots[nSlot] = tSlot;
    nBoundMask = (nBoundMask & ~(1ull << nSlot)) | ((unsigned long long)(aSlots[nSlot].pResource != nullptr) << nSlot);
    pDevice->pVtbl->pfnSetSlots(pDevice, nSlot, 1, &aSlots[nSlot], nullptr);
}

// Unbinds every bound slot in nMask on the device, remembering each slot's previous binding first, then
// recomputes the bound range.
// 0x00000001409D8440
void SlotCache_1409D8440::Unbind(Device_1409D8440* pDevice, unsigned long long nMask)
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
        Slot_1409D8440& tSlot = aSlots[nSlot];
        tSlot.pResource = nullptr;
        Set(nSlot, tSlot, pDevice);
    }

    unsigned long long nNow = nBoundMask;
    tRange = BoundRange_1409D8440();
    unsigned long nIndex;
    tRange.nFirst = _BitScanForward64(&nIndex, nNow) ? nIndex : 0;
    unsigned long nLast;
    if (_BitScanReverse64(&nLast, nNow))
        tRange.nCount = nLast - tRange.nFirst + 1;
}
