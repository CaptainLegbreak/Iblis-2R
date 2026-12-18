// Clears the count at +0x08, releases the block at +0x00 (0x140A3BEB0 with 0, 0) and clears it and the 8 bytes at
// +0x0C. Written from the disassembly.

#pragma pack(push, 4)
struct sub_0000000140CBC050_Object
{
    void* pData;                                     // +0x00
    int nCount;                                      // +0x08
    unsigned long long n0C;                          // +0x0C
};
#pragma pack(pop)

void sub_0000000140A3BEB0(void* pObject, int nValue, unsigned int nFlags);   // 0x0000000140A3BEB0

// 0x0000000140CBC050
void sub_0000000140CBC050(sub_0000000140CBC050_Object* pObject)
{
    pObject->nCount = 0;
    if (pObject->pData)
    {
        sub_0000000140A3BEB0(pObject->pData, 0, 0);
        pObject->pData = nullptr;
    }

    pObject->n0C = 0;
}
