struct Info_1407DFA10
{
    unsigned char aUnknown00[0x10];
    long long nId;              // 0x10
    unsigned char aUnknown18[2];
    signed char nFlags;         // 0x1A
};

struct Source_1407DFA10
{
    virtual void Slot0();
    virtual Info_1407DFA10* GetInfo();
};

struct Filter_1407DFA10
{
    unsigned char aUnknown00[0x24];
    int nId;                    // 0x24
};

// True when the source's info carries this filter's id and has its top flag bit set.
// 0x00000001407DFA10
bool sub_00000001407DFA10(Filter_1407DFA10* pFilter, Source_1407DFA10* pSource)
{
    Info_1407DFA10* pInfo = pSource->GetInfo();
    if (pInfo && pInfo->nId == pFilter->nId && pSource->GetInfo()->nFlags < 0)
        return true;
    return false;
}
