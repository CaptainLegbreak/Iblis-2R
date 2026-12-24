struct Context_140B5B2D0
{
    char _unk0x00[0x98];
    unsigned long long Rsp;             // 0x98
    char _unk0xA0[0xF8 - 0xA0];
    unsigned long long Rip;             // 0xF8
};

void sub_0000000140B5A200(void* pAddress, char* pModule, unsigned int nModuleSize, unsigned int* pSection, unsigned int* pOffset);   // 0x0000000140B5A200
int sub_0000000140B5B2D0(Context_140B5B2D0* pContext);   // 0x0000000140B5B2D0
int sub_00000001414E6E40(const char* szLeft, const char* szRight);   // 0x00000001414E6E40

// Walks up to 100 frames of a captured context and returns the depth of the first frame that is in kernel32.dll
// right after a frame that is not (100 when there is none).
// 0x0000000140B5B860
unsigned int sub_0000000140B5B860(Context_140B5B2D0* pContext)
{
    unsigned int nDepth = 100;
    bool bWasKernel = false;
    for (unsigned int i = 0; i < 100; ++i)
    {
        unsigned int nOffset;
        unsigned int nSection;
        char szModule[260];
        sub_0000000140B5A200((void*)pContext->Rip, szModule, sizeof(szModule), &nSection, &nOffset);
        const char* pName = szModule;
        for (const char* p = szModule; *p; ++p)
        {
            if (*p == '/' || *p == '\\')
                pName = p + 1;
        }
        int nCompare = sub_00000001414E6E40(pName, "kernel32.dll");
        if (nCompare == 0 && !bWasKernel)
            nDepth = i;
        bWasKernel = nCompare == 0;
        if (!sub_0000000140B5B2D0(pContext))
            break;
    }
    return nDepth;
}
