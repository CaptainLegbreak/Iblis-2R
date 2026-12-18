// Factory: allocates 0x2D8 bytes through 0x140A3C8A0 (flags 0x80000000) and runs the constructor 0x140AF6410 on them; null
// when the allocation fails. Written from the disassembly.

void* sub_0000000140A3C8A0(int nSize, int nArg2, int nArg3, unsigned int nFlags);   // 0x0000000140A3C8A0
void* sub_0000000140AF6410(void* pObject);   // 0x0000000140AF6410

// 0x0000000140AFB030
void* sub_0000000140AFB030()
{
    void* pObject = sub_0000000140A3C8A0(0x2D8, 0, 0, 0x80000000);
    if (pObject)
    {
        return sub_0000000140AF6410(pObject);
    }

    return nullptr;
}
