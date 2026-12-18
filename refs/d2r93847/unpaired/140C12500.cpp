// Factory: allocates 0x68 bytes through 0x140A3C8A0 (flags 0x80000000) and runs the constructor 0x140C07F00 on them; null
// when the allocation fails. Written from the disassembly.

void* sub_0000000140A3C8A0(int nSize, int nArg2, int nArg3, unsigned int nFlags);   // 0x0000000140A3C8A0
void* sub_0000000140C07F00(void* pObject);   // 0x0000000140C07F00

// 0x0000000140C12500
void* sub_0000000140C12500()
{
    void* pObject = sub_0000000140A3C8A0(0x68, 0, 0, 0x80000000);
    if (pObject)
    {
        return sub_0000000140C07F00(pObject);
    }

    return nullptr;
}
