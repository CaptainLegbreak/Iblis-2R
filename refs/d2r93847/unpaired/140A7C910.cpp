// 0x0000000140A7C910  factory
// Allocates 0xC0 bytes through 0x140A3C8A0 (flags 0x80000000) and runs the constructor 0x140A77E60 on them; null when the
// allocation fails. Same shape as the verified 0x140A87720.

void* sub_0000000140A3C8A0(int nSize, int nArg2, int nArg3, unsigned int nFlags);   // 0x0000000140A3C8A0
void* sub_0000000140A77E60(void* pObject);   // 0x0000000140A77E60

// 0x0000000140A7C910
void* sub_0000000140A7C910()
{
    void* pObject = sub_0000000140A3C8A0(0xC0, 0, 0, 0x80000000);
    if (pObject)
    {
        return sub_0000000140A77E60(pObject);
    }

    return nullptr;
}
