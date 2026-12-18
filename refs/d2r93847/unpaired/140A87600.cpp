// 0x0000000140A87600  factory
// Allocates 0x168 bytes through 0x140A3C8A0 (flags 0x80000000) and runs the constructor 0x140A836E0 on them; null when the
// allocation fails. Same shape as the verified 0x140A87720.

void* sub_0000000140A3C8A0(int nSize, int nArg2, int nArg3, unsigned int nFlags);   // 0x0000000140A3C8A0
void* sub_0000000140A836E0(void* pObject);   // 0x0000000140A836E0

// 0x0000000140A87600
void* sub_0000000140A87600()
{
    void* pObject = sub_0000000140A3C8A0(0x168, 0, 0, 0x80000000);
    if (pObject)
    {
        return sub_0000000140A836E0(pObject);
    }

    return nullptr;
}
