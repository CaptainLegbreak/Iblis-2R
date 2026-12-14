struct Data_140620090
{
    char aData[0x9B];
};

struct Object_140620090
{
    char unk0x00[0x60];
    Data_140620090 tData;                   // 0x60
};

// 0x0000000140620090
void sub_0000000140620090(Object_140620090* pThis, const Data_140620090* pData)
{
    pThis->tData = *pData;
}
