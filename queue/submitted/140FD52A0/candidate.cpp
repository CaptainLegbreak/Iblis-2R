struct Range_140FD52A0
{
    void* pBegin;
    int nCount;
    int nCapacity;

    Range_140FD52A0() : pBegin(0), nCount(0), nCapacity(0) {}
};

struct Source_140FD52A0
{
    char unk0x00[0x38];
    int nKind;                              // 0x38
};

void* sub_0000000140FD4610(Source_140FD52A0* pSource, int nKind, int nFlags, int nZero, void* pOwner, void* pContext, const Range_140FD52A0& range, void* pExtra, void* pNull);   // 0x0000000140FD4610

// 0x0000000140FD52A0
void* sub_0000000140FD52A0(void* pOwner, Source_140FD52A0* pSource, void* pContext, int nFlags, void* pExtra)
{
    return sub_0000000140FD4610(pSource, pSource->nKind, nFlags, 0, pOwner, pContext, Range_140FD52A0(), pExtra, 0);
}
