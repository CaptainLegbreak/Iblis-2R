struct D2AnimSeqTxt { unsigned char pad0x00[5]; unsigned char nEvent; };
struct D2UnitStrc
{
    unsigned char pad0x00[0x40];
    D2AnimSeqTxt* pAnimSeq;
    unsigned int dwSeqFrameCount;
};
struct D2AnimDataRecordStrc { unsigned char pad0x00[8]; int dwFrames; };
D2AnimDataRecordStrc* UNITS_GetAnimData(const D2UnitStrc*); // 0x0000000140349480
// 0x000000014033AD00
int sub_000000014033AD00(const D2UnitStrc* pUnit, int nFrame)
{
    int i = nFrame + 1;
    long long j = i;
    if (const D2AnimSeqTxt* pSeq = pUnit->pAnimSeq)
    {
        const int nFrames = static_cast<int>(pUnit->dwSeqFrameCount) >> 8;
        if (i >= nFrames)
            return nFrame;
        const long long nLimit = nFrames;
        const unsigned char* pEvent = &pSeq[j].nEvent;
        do
        {
            if (*pEvent)
                return i;
            ++i;
            ++j;
            pEvent += sizeof(*pSeq);
        } while (j < nLimit);
        return nFrame;
    }
    else
    {
        const D2AnimDataRecordStrc* pData = UNITS_GetAnimData(pUnit);
        const long long nFrames = pData->dwFrames;
        const auto* pFlags = reinterpret_cast<const unsigned char*>(pData) + 0x10;
        for (; j < nFrames; ++i, ++j)
            if (pFlags[j])
                return i;
    }
    return nFrame;
}

