extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_14132B2C0
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    void Clear()
    {
        pData[0] = '\0';
        nSize = 0;
    }
};

extern ProtoString_14132B2C0* g_0000000141CFBD30;   // 0x0000000141CFBD30

struct Writer_14137EFF0
{
    void* pVtbl;                            // 0x00
    ProtoString_14132B2C0 text;                  // 0x08
    char unk0x18[0x30 - 0x18];
    unsigned int nFlags;                    // 0x30
    void* pPending;                         // 0x38
    unsigned long long nPending;            // 0x40
    ProtoString_14132B2C0* pOutput;              // 0x48
};

// 0x000000014137EFF0
void sub_000000014137EFF0(Writer_14137EFF0* pWriter)
{
    if (pWriter->nFlags & 7)
    {
        memset(&pWriter->pPending, 0, 16);
        if (static_cast<bool>((pWriter->nFlags >> 2) & 1) && pWriter->pOutput != g_0000000141CFBD30)
            pWriter->pOutput->Clear();
    }

    memset(&pWriter->nFlags, 0, sizeof(pWriter->nFlags));
    pWriter->text.Clear();
}
