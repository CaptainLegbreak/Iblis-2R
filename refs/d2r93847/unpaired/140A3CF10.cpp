// Small-buffer release: frees the data through 0x140A3BEB0 unless it points at the inline buffer at +0x08, and
// clears the pointer. Written from the disassembly.

struct sub_0000000140A3CF10_Buffer
{
    void* pData;                                     // +0x00
    unsigned char aInline[0x8];                      // +0x08
};

void sub_0000000140A3BEB0(void* pObject, int nValue, unsigned int nFlags);   // 0x0000000140A3BEB0

// 0x0000000140A3CF10
void sub_0000000140A3CF10(sub_0000000140A3CF10_Buffer* pBuffer)
{
    if (pBuffer->pData != pBuffer->aInline)
    {
        sub_0000000140A3BEB0(pBuffer->pData, 0, 0);
        pBuffer->pData = nullptr;
    }
}
