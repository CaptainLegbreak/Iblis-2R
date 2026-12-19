struct Slot_14092A410
{
    void* pData;                        // 0x00
    int nCount;                         // 0x08

    bool IsSet() const { return pData && nCount; }
};

struct Object_14092A410
{
    char _unk0x00[0x48];
    Slot_14092A410 aSlots[5];           // 0x48

    bool sub_000000014092A410() const;
};

// 0x000000014092A410
bool Object_14092A410::sub_000000014092A410() const
{
    if (!aSlots[0].IsSet() && !aSlots[1].IsSet() && !aSlots[2].IsSet() && !aSlots[3].IsSet() && !aSlots[4].IsSet())
        return true;
    if (aSlots[1].IsSet() && aSlots[1].nCount != aSlots[0].nCount)
        return true;
    if (aSlots[2].IsSet() && aSlots[2].nCount != aSlots[0].nCount)
        return true;
    if (aSlots[3].IsSet() && aSlots[3].nCount != aSlots[0].nCount)
        return true;
    if (aSlots[4].IsSet() && aSlots[4].nCount != aSlots[0].nCount)
        return true;
    return false;
}
