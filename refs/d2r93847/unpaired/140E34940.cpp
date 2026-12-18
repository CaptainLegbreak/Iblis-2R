struct sub_0000000140E34940_Self
{
    char _unk0x00[0x8E7C];
    int nMode;                                       // +0x8E7C
};

void sub_0000000140E8EA10(void* pCache, int nValue);   // 0x0000000140E8EA10
extern char g_0000000142293C98[];   // 0x0000000142293C98

// 0x0000000140E34940
void sub_0000000140E34940(sub_0000000140E34940_Self* pSelf, unsigned char nMode)
{
    if (pSelf->nMode != nMode)
    {
        pSelf->nMode = nMode;
        sub_0000000140E8EA10(g_0000000142293C98, 5 - nMode);
    }
}
