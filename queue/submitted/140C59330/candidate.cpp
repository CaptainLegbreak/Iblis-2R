struct D2Flags140C59330Strc
{
    char nFirst;                        // 0x00
    char nSecond;                       // 0x01
};

char* sub_0000000140C062C0();   // 0x0000000140C062C0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype
void sub_0000000140C28AF0(char* pObject, D2Flags140C59330Strc* pFlags);   // 0x0000000140C28AF0
// iblis: differs legacy source spelling; ABI-identical to the verified prototype

// 0x0000000140C59330
void sub_0000000140C59330(void* pUnused)
{
    char* pObject = sub_0000000140C062C0() + 0x50B5F0;
    D2Flags140C59330Strc tFlags;
    tFlags.nSecond = 0;
    sub_0000000140C28AF0(pObject, &tFlags);
}
