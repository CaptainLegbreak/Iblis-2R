// 0x0000000140A9A430  factory
// Allocates 0x188 bytes through 0x140A3C8A0 (flags 0x80000000) and runs the constructor 0x140A97CC0 on them; null when the
// allocation fails. Written from the disassembly, in the shape of the verified sibling 0x140A87690.

void* sub_0000000140A3C8A0(int nSize, int nArg2, int nArg3, unsigned int nFlags);   // 0x0000000140A3C8A0
void* sub_0000000140A97CC0(void* pObject);   // 0x0000000140A97CC0

// 0x0000000140A9A430
void* sub_0000000140A9A430()
{
    void* pObject = sub_0000000140A3C8A0(0x188, 0, 0, 0x80000000);
    if (pObject)
    {
        return sub_0000000140A97CC0(pObject);
    }

    return nullptr;
}
