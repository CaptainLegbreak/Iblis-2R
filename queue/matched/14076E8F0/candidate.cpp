struct Info_14076E8F0
{
    unsigned char aUnknown00[0x10];
    long long nId;              // 0x10
    unsigned char aUnknown18[2];
    signed char nFlags;         // 0x1A
};

struct Source_14076E8F0
{
    virtual void Slot0();
    virtual Info_14076E8F0* GetInfo();
};

struct Filter_14076E8F0
{
    unsigned char aUnknown00[0x24];
    int nId;                    // 0x24
};

// True when the source's info carries this filter's id and has its top flag bit set.
// 0x000000014076E8F0
bool sub_000000014076E8F0(Filter_14076E8F0* pFilter, Source_14076E8F0* pSource)
{
    Info_14076E8F0* pInfo = pSource->GetInfo();
    if (pInfo && pInfo->nId == pFilter->nId && pSource->GetInfo()->nFlags < 0)
        return true;
    return false;
}
