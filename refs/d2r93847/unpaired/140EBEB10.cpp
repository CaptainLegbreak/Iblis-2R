// Factory: allocates 0x70 bytes through 0x140A3C8A0 (flags 0x80000000) and runs the constructor 0x14100BB10 on them; null
// when the allocation fails. Written from the disassembly.

void* sub_0000000140A3C8A0(int nSize, int nArg2, int nArg3, unsigned int nFlags);   // 0x0000000140A3C8A0
void* sub_000000014100BB10(void* pObject);   // 0x000000014100BB10

// 0x0000000140EBEB10
void* sub_0000000140EBEB10()
{
    void* pObject = sub_0000000140A3C8A0(0x70, 0, 0, 0x80000000);
    if (pObject)
    {
        return sub_000000014100BB10(pObject);
    }

    return nullptr;
}
