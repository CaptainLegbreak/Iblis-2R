struct StringBuf_141357450
{
    void* pVtbl;                            // 0x00
    char unk0x08[0x18 - 0x08];
    char** ppGetFirst;                      // 0x18
    char unk0x20[0x38 - 0x20];
    char** ppGetNext;                       // 0x38
    char unk0x40[0x50 - 0x40];
    int* pGetCount;                         // 0x50
    char unk0x58[0x70 - 0x58];
    int nState;                             // 0x70

    char* gptr() const { return *ppGetNext; }
    char* eback() const { return *ppGetFirst; }
    void gbump(int nOffset)
    {
        *pGetCount -= nOffset;
        *ppGetNext += nOffset;
    }

    int pbackfail(int nMeta);
};

// 0x0000000141357450
int StringBuf_141357450::pbackfail(int nMeta)
{
    if (gptr() == 0 || gptr() <= eback()
        || (nMeta != -1 && (char)nMeta != gptr()[-1] && (nState & 2)))
        return -1;

    gbump(-1);
    if (nMeta != -1)
        *gptr() = (char)nMeta;
    return nMeta == -1 ? 0 : nMeta;
}
