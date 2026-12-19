struct Slot_14092A230
{
    void* pItem;
    int nCount;
    char padC[4];

    bool IsSet() const { return pItem && nCount != 0; }
};

struct Slots_14092A230
{
    Slot_14092A230 aSlots[7];

    bool AnySet() const
    {
        return aSlots[0].IsSet() || aSlots[1].IsSet() || aSlots[2].IsSet() || aSlots[3].IsSet() || aSlots[4].IsSet() ||
               aSlots[5].IsSet() || aSlots[6].IsSet();
    }
};

// True when no slot is set, or when the set slots from the third on disagree with the first slot's count (the
// second slot's count when the first is not set).
// 0x000000014092A230
bool sub_000000014092A230(const Slots_14092A230* pThis)
{
    if (!pThis->AnySet())
        return true;
    int nCount = pThis->aSlots[0].IsSet() ? pThis->aSlots[0].nCount : pThis->aSlots[1].nCount;
    if (pThis->aSlots[2].IsSet() && pThis->aSlots[2].nCount != nCount)
        return true;
    if (pThis->aSlots[3].IsSet() && pThis->aSlots[3].nCount != nCount)
        return true;
    if (pThis->aSlots[4].IsSet() && pThis->aSlots[4].nCount != nCount)
        return true;
    if (pThis->aSlots[5].IsSet() && pThis->aSlots[5].nCount != nCount)
        return true;
    if (pThis->aSlots[6].IsSet() && pThis->aSlots[6].nCount != nCount)
        return true;
    return false;
}
