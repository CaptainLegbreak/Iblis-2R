// Factory: allocates 0x178 bytes through 0x140A3C8A0 (flags 0x80000000) and constructs them with 0x140ACC650 and
// the global 0x142293DC0; null when the allocation fails. Written from the disassembly.

void* sub_0000000140A3C8A0(int nSize, int nArg2, int nArg3, unsigned int nFlags);   // 0x0000000140A3C8A0
void* sub_0000000140ACC650(void* pObject, int nValue);   // 0x0000000140ACC650
extern int g_0000000142293DC0;   // 0x0000000142293DC0

// 0x0000000140ACC920
void* sub_0000000140ACC920()
{
    void* pObject = sub_0000000140A3C8A0(0x178, 0, 0, 0x80000000);
    if (pObject)
    {
        return sub_0000000140ACC650(pObject, g_0000000142293DC0);
    }

    return nullptr;
}
