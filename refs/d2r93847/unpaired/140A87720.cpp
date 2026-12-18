// 0x0000000140A87720  factory
// Allocates 0x88 bytes through 0x140A3C8A0 (flags 0x80000000) and runs the constructor 0x140A83A10 on them; null when the
// allocation fails. Written from the disassembly, in the shape of the verified sibling 0x140A87690.

void* sub_0000000140A3C8A0(int nSize, int nArg2, int nArg3, unsigned int nFlags);   // 0x0000000140A3C8A0
void* sub_0000000140A83A10(void* pObject);   // 0x0000000140A83A10

// 0x0000000140A87720
void* sub_0000000140A87720()
{
    void* pObject = sub_0000000140A3C8A0(0x88, 0, 0, 0x80000000);
    if (pObject)
    {
        return sub_0000000140A83A10(pObject);
    }

    return nullptr;
}
