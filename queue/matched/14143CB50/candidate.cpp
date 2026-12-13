// 0x000000014143CB50  runs the source's check and, when it passes, the follow-up step

struct sub_000000014143CB50_Source
{
    virtual void Slot0();
    virtual void Slot1();
    virtual bool Check();
};

struct sub_000000014143CB50_Reader
{
    void* pUnused00;                        // 0x00
    sub_000000014143CB50_Source* pSource;   // 0x08
};

void sub_000000014143C730(sub_000000014143CB50_Reader* pReader);   // 0x000000014143C730

// 0x000000014143CB50
bool sub_000000014143CB50(sub_000000014143CB50_Reader* pReader)
{
    bool bResult = pReader->pSource->Check();
    if (bResult)
        sub_000000014143C730(pReader);
    return bResult;
}
