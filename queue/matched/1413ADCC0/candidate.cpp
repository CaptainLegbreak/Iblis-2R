// 0x00000001413ADCC0  runs the source's check and, when it passes, the follow-up step

struct sub_00000001413ADCC0_Source
{
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Check();
};

struct sub_00000001413ADCC0_Reader
{
    void* pUnused00;                        // 0x00
    sub_00000001413ADCC0_Source* pSource;   // 0x08
};

void sub_00000001413AD8A0(sub_00000001413ADCC0_Reader* pReader);   // 0x00000001413AD8A0

// 0x00000001413ADCC0
bool sub_00000001413ADCC0(sub_00000001413ADCC0_Reader* pReader)
{
    bool bResult = pReader->pSource->Check();
    if (bResult)
        sub_00000001413AD8A0(pReader);
    return bResult;
}
