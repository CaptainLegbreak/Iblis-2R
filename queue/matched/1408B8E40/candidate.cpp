struct Slot_1408B8E40
{
    void* pData;                        // 0x00
    int nCount;                         // 0x08

    bool IsSet() const { return pData && nCount; }
};

struct Object_1408B8E40
{
    char _unk0x00[0x48];
    Slot_1408B8E40 aSlots[5];           // 0x48

    bool sub_00000001408B8E40() const;
};

// 0x00000001408B8E40
bool Object_1408B8E40::sub_00000001408B8E40() const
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
