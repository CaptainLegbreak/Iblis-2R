// 0x00000001413AD280  how much is left between two positions, or 0 in state 2

struct sub_00000001413AD280_Source
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual int GetState();
};

struct sub_00000001413AD280_Reader
{
    void* pUnused00;                        // 0x00
    sub_00000001413AD280_Source* pSource;   // 0x08
    char pad10[0x70];
    long long nEnd;                         // 0x80
    long long nPosition;                    // 0x88
};

// 0x00000001413AD280
long long sub_00000001413AD280(sub_00000001413AD280_Reader* pReader)
{
    if (pReader->pSource->GetState() == 2)
        return 0;
    return pReader->nEnd - pReader->nPosition;
}
