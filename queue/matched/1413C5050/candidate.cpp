struct D2UnknownResultStrc
{
    char unk0x000[0x1F0];
    void* p1F0;                             // 0x1F0
};

struct D2UnknownStrc
{
    char unk0x00[0x38];
    char pEntries[8];                         // 0x38
};

D2UnknownResultStrc* sub_00000001413C9F80(void* pData);   // 0x00000001413C9F80
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x00000001413C5050
void* sub_00000001413C5050(D2UnknownStrc* pThis)
{
    return sub_00000001413C9F80(pThis->pEntries)->p1F0;
}
