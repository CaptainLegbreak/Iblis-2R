struct D2Flags140BDDF30Strc
{
    char nFirst;                        // 0x00
    char nSecond;                       // 0x01
};

char* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140BADC00(char* pObject, D2Flags140BDDF30Strc* pFlags);   // 0x0000000140BADC00
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140BDDF30
void sub_0000000140BDDF30(void* pUnused)
{
    char* pObject = sub_0000000140B8B7B0() + 0x50B5F0;
    D2Flags140BDDF30Strc tFlags;
    tFlags.nSecond = 0;
    sub_0000000140BADC00(pObject, &tFlags);
}
