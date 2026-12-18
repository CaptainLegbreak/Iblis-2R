// Releases the block at +0x00 (0x140A3BEB0 with 0, 0) and clears it with the value at +0x08. Written from the
// disassembly.

struct sub_0000000140C8E9E0_Object
{
    void* pData;                                     // +0x00
    unsigned long long nSize;                        // +0x08
};

void sub_0000000140A3BEB0(void* pObject, int nValue, unsigned int nFlags);   // 0x0000000140A3BEB0

// 0x0000000140C8E9E0
void sub_0000000140C8E9E0(sub_0000000140C8E9E0_Object* pObject)
{
    if (pObject->pData)
    {
        sub_0000000140A3BEB0(pObject->pData, 0, 0);
        pObject->pData = nullptr;
    }

    pObject->nSize = 0;
}
