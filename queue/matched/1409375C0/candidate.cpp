struct Unk1409375C0
{
    char unk0x00[0x4E4];
    int n4E4;                               // 0x4E4
};

void sub_0000000140EE8F80(char* pTarget, char* pSource, const int* pValue);   // 0x0000000140EE8F80

// 0x00000001409375C0
void sub_00000001409375C0(Unk1409375C0* pThis, void* pUnused, char* pTarget, char* pSource)
{
    int nValue = pThis->n4E4;
    sub_0000000140EE8F80(pTarget + 0x10, pSource + 0x10, &nValue);
}
