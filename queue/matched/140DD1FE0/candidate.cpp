struct Object_140DD1FE0
{
    char unk0x00[0x334];
    int nMode;                  // 0x334
    int nEnabled;               // 0x338
    char unk0x33C[0xC];
    bool bDisabled;             // 0x348
};

void sub_0000000140DD1D00(Object_140DD1FE0* pObject, unsigned char nIndex, void* pUnused, int nSize);   // 0x0000000140DD1D00

// 0x0000000140DD1FE0
void sub_0000000140DD1FE0(Object_140DD1FE0* pObject)
{
    int nSize;
    if (pObject->nEnabled && !pObject->bDisabled)
        nSize = !pObject->nMode ? 0x80 : 0x70;
    else
        nSize = 0x70;
    for (unsigned char i = 0; i <= 3; ++i)
        sub_0000000140DD1D00(pObject, i, nullptr, nSize);
}
