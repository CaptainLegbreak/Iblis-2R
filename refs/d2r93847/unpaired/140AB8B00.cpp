// Factory: allocates 0x1A0 bytes through 0x140A3C8A0 (flags 0x80000000) and runs the constructor 0x140AB25B0 on them; null
// when the allocation fails. Written from the disassembly.

void* sub_0000000140A3C8A0(int nSize, int nArg2, int nArg3, unsigned int nFlags);   // 0x0000000140A3C8A0
void* sub_0000000140AB25B0(void* pObject);   // 0x0000000140AB25B0

// 0x0000000140AB8B00
void* sub_0000000140AB8B00()
{
    void* pObject = sub_0000000140A3C8A0(0x1A0, 0, 0, 0x80000000);
    if (pObject)
    {
        return sub_0000000140AB25B0(pObject);
    }

    return nullptr;
}
