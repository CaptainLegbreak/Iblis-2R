// 0x0000000140A9A460  factory
// Allocates 0xD0 bytes through 0x140A3C8A0 (flags 0x80000000) and runs the constructor 0x140A97DC0 on them; null when the
// allocation fails. Written from the disassembly, in the shape of the verified sibling 0x140A87690.

void* sub_0000000140A3C8A0(int nSize, int nArg2, int nArg3, unsigned int nFlags);   // 0x0000000140A3C8A0
void* sub_0000000140A97DC0(void* pObject);   // 0x0000000140A97DC0

// 0x0000000140A9A460
void* sub_0000000140A9A460()
{
    void* pObject = sub_0000000140A3C8A0(0xD0, 0, 0, 0x80000000);
    if (pObject)
    {
        return sub_0000000140A97DC0(pObject);
    }

    return nullptr;
}
