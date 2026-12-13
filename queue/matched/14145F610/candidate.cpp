struct D2UnknownResultStrc
{
    char unk0x000[0x158];
    void* pValue;                           // 0x158
};

D2UnknownResultStrc* sub_000000014145A8A0(void* pOwner);   // 0x000000014145A8A0

// 0x000000014145F610
void* sub_000000014145F610(char* pThis)
{
    return sub_000000014145A8A0(pThis - 0x10)->pValue;
}
