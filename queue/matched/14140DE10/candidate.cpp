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

struct Writer_14140DE10
{
    void* pVtbl;                            // 0x00
    ProtoString_1413B9650 text;                  // 0x08
    char unk0x18[0x30 - 0x18];
    unsigned int nFlags;                    // 0x30
    void* pPending;                         // 0x38
    unsigned long long nPending;            // 0x40
    ProtoString_1413B9650* pOutput;              // 0x48
};

// 0x000000014140DE10
void sub_000000014140DE10(Writer_14140DE10* pWriter)
{
    if (pWriter->nFlags & 7)
    {
        memset(&pWriter->pPending, 0, 16);
        if (static_cast<bool>((pWriter->nFlags >> 2) & 1) && pWriter->pOutput != g_0000000141DEAF58)
            pWriter->pOutput->Clear();
    }

    memset(&pWriter->nFlags, 0, sizeof(pWriter->nFlags));
    pWriter->text.Clear();
}
