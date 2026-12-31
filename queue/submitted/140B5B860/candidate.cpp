struct Context_140B5B2D0
{
    char _unk0x00[0x98];
    unsigned long long Rsp; // 0x98
    char _unk0xA0[0xF8 - 0xA0];
    unsigned long long Rip; // 0xF8
};

int sub_00000001414E6E40(const char* szLeft, const char* szRight); // 0x00000001414E6E40
void sub_0000000140B5A200(void* pAddress, char* szModule, unsigned int nModuleSize, unsigned int* pSection,
                          unsigned int* pOffset);      // 0x0000000140B5A200
int sub_0000000140B5B2D0(Context_140B5B2D0* pContext); // 0x0000000140B5B2D0

// The part of a path behind its last slash or backslash.
inline const char* FileName(char* szPath)
{
    char* szName = szPath;
    for (;;)
    {
        switch (*szPath++)
        {
        case 0:
            return szName;
        case '/':
        case '\\':
            szName = szPath;
        }
    }
}

// Walks up the stack of a captured context, at most 100 frames, and returns the first frame of the topmost run inside kernel32.dll.
// 0x0000000140B5B860
int sub_0000000140B5B860(Context_140B5B2D0* pContext)
{

    unsigned char bWasKernel32 = 0;
    unsigned int nFrame = 100;
    for (unsigned int i = 0; i < 100; ++i)
    {
        unsigned int nOffset;
        char szModule[272];
        unsigned int nSection;
        sub_0000000140B5A200((void*)pContext->Rip, szModule, 260, &nSection, &nOffset);
        const bool bKernel32 = !sub_00000001414E6E40(FileName(szModule), "kernel32.dll");
        if (bKernel32 && !bWasKernel32)
            nFrame = i;
        bWasKernel32 = bKernel32;
        if (!sub_0000000140B5B2D0(pContext))
            break;
    }
    return nFrame;
}
