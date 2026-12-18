// ProcessGameLoadBVT.cpp: when the test's object (+8) is in state 1 (classic), logs and converts it to the
// expansion (0x1402D1990).

struct sub_00000001402507E0_Object
{
    unsigned char _unk0x000[0x124];
    unsigned char nState;                              // +0x124
};

struct sub_00000001402507E0_Test
{
    void* pUnk00;
    void* pHandle;                                     // +0x08
    char _unk0x10[0x20];
    const char* szName;                                // +0x30
};

sub_00000001402507E0_Object* sub_00000001402D3270(void* pHandle);   // 0x00000001402D3270
void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050
void sub_00000001402D1990();   // 0x00000001402D1990

// 0x00000001402507E0
void sub_00000001402507E0(sub_00000001402507E0_Test* pTest)
{
    sub_00000001402507E0_Object* pObject = sub_00000001402D3270(pTest->pHandle);
    if (pObject && pObject->nState == 1)
    {
#line 289 "D2Client\\src\\Game\\BVT\\ProcessGameLoadBVT.cpp"
        sub_000000014123B050_Log("Bvt", 2, __FILE__, __LINE__, "Converting from Classic to Expansion: %s", pTest->szName);
        sub_00000001402D1990();
    }
}
