// 0x0000000140A794E0  returns the block at +0x124, refreshing it first through virtual slot 6 when +0x134 is set
// D2R-only (unidentified class).

struct D2Data140A794E0Strc
{
    int nValues[4];
};

struct D2Owner140A794E0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Refresh();                            // slot 6

    char _unk0x008[0x124 - 0x8];
    D2Data140A794E0Strc tData;                         // +0x124
    bool bDirty;                                       // +0x134

    D2Data140A794E0Strc* GetData();
};

// 0x0000000140A794E0
D2Data140A794E0Strc* D2Owner140A794E0::GetData()
{
    if (bDirty)
    {
        Refresh();
    }
    return &tData;
}
