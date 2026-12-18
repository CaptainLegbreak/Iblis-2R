// Factory: allocates 0xB0 bytes through 0x140A3C8A0 (flags 0x80000000) and runs the constructor 0x140AAF6A0 on them; null
// when the allocation fails. Written from the disassembly.

void* sub_0000000140A3C8A0(int nSize, int nArg2, int nArg3, unsigned int nFlags);   // 0x0000000140A3C8A0
void* sub_0000000140AAF6A0(void* pObject);   // 0x0000000140AAF6A0

// 0x0000000140AB0760
void* sub_0000000140AB0760()
{
    void* pObject = sub_0000000140A3C8A0(0xB0, 0, 0, 0x80000000);
    if (pObject)
    {
        return sub_0000000140AAF6A0(pObject);
    }

    return nullptr;
}
