struct D2UnknownResultStrc
{
    char unk0x000[0x148];
    void* pValue;                           // 0x148
};

D2UnknownResultStrc* sub_000000014145A8A0(void* pOwner);   // 0x000000014145A8A0

// 0x000000014145F5F0
void* sub_000000014145F5F0(char* pThis)
{
    return sub_000000014145A8A0(pThis - 0x10)->pValue;
}
