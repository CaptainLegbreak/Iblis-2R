void sub_0000000140BD1C10(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
void sub_0000000140BC60B0(void* a0, void* a1, void* a2, int a3);   // 0x0000000140BC60B0
// iblis: differs the second argument is the text buffer's size here
extern "C" void* memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
struct Key_140B4C7D0
{
    unsigned long long aWords[2];
};
struct Patch_140B4C7D0
{
    char aUnk00[0x58];
    Key_140B4C7D0 tKey;                     // 0x58
    unsigned int nSize;                     // 0x68
    char aUnk6C[0x88 - 0x6C];
    char* pBuffer;                          // 0x88
    char aUnk90[0xB8 - 0x90];
    int nIndex;                             // 0xB8
};
// Copies a downloaded span into the patch buffer at its offset; logs the key and the span and fails when the span
// does not fit the patch. The first span's index is kept.
// 0x0000000140B4C7D0
bool sub_0000000140B4C7D0(Patch_140B4C7D0* pThis, int nIndex, const void* pData, unsigned int nSize, unsigned int nOffset)
{
    if (pThis->nIndex == -1)
        pThis->nIndex = nIndex;
    if (nSize <= pThis->nSize && nOffset <= pThis->nSize - nSize)
    {
        memcpy(pThis->pBuffer + nOffset, pData, nSize);
        return true;
    }
    char szKey[33];
    sub_0000000140BC60B0(szKey, reinterpret_cast<void*>(sizeof(szKey)), &pThis->tKey, 16);
    sub_0000000140BD1C10("tact", 4, "<>", 0, "Invalid offset & size encountered when downloading patch key %s. Patch size is %u, but got span of { %u, %u }",
                         szKey, pThis->nSize, nOffset, nSize);
    return false;
}
