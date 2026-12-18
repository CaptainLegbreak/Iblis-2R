// Refills the reader (0x1400A9250), sets its end (+0x18) to the base (+0x08) plus the size (+0x40) and returns the
// byte at the cursor (+0x10), or -1 at the end. Written from the disassembly.

struct sub_00000001400A9E30_Reader
{
    void* p00;                                       // +0x00
    unsigned char* pBase;                            // +0x08
    unsigned char* pCursor;                          // +0x10
    unsigned char* pEnd;                             // +0x18
    char _unk0x20[0x20];
    unsigned long long nSize;                        // +0x40
};

void sub_00000001400A9250(void* pObject);   // 0x00000001400A9250

// 0x00000001400A9E30
int sub_00000001400A9E30(sub_00000001400A9E30_Reader* pReader)
{
    sub_00000001400A9250(pReader);
    pReader->pEnd = pReader->pBase + pReader->nSize;
    if (pReader->pCursor < pReader->pEnd)
    {
        return *pReader->pCursor;
    }

    return -1;
}
