// Factory: allocates 0x1C8 bytes through 0x140A3C8A0 (flags 0x80000000) and runs the constructor 0x140B24D30 on them; null
// when the allocation fails. Written from the disassembly.

void* sub_0000000140A3C8A0(int nSize, int nArg2, int nArg3, unsigned int nFlags);   // 0x0000000140A3C8A0
void* sub_0000000140B24D30(void* pObject);   // 0x0000000140B24D30

// 0x0000000140B28040
void* sub_0000000140B28040()
{
    void* pObject = sub_0000000140A3C8A0(0x1C8, 0, 0, 0x80000000);
    if (pObject)
    {
        return sub_0000000140B24D30(pObject);
    }

    return nullptr;
}
