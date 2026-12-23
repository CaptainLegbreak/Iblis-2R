extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_1413B9650
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08

    void Clear()
    {
        pData[0] = '\0';
        nSize = 0;
    }
};

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct Writer_1413E5BD0
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 text;                  // 0x08
    char unk0x18[0x30 - 0x18];
    unsigned int nFlags;                     // 0x30
    ProtoString_1413B9650* pOutput;              // 0x38
    void* pPending;                         // 0x40
    int nPending;                           // 0x48
};

// 0x00000001413E5BD0
void sub_00000001413E5BD0(Writer_1413E5BD0* pWriter)
{
    if (pWriter->nFlags & 0xF)
    {
        memset(&pWriter->pPending, 0, 12);
        if ((pWriter->nFlags & 1) && pWriter->pOutput != g_0000000141DEAF58)
            pWriter->pOutput->Clear();
    }

    memset(&pWriter->nFlags, 0, sizeof(pWriter->nFlags));
    pWriter->text.Clear();
}
