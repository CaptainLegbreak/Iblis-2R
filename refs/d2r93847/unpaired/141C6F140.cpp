// Looks up the entry 0x141C6EBC0 gives for the key 0x141C6FDF0 computes, and hands the argument to 0x141C6EB20 on
// it. Written from the disassembly.

int sub_0000000141C6FDF0(void* pObject);   // 0x0000000141C6FDF0
void* sub_0000000141C6EBC0(void* pObject, int nKey);   // 0x0000000141C6EBC0
void* sub_0000000141C6EB20(void* pEntry, void* pArg);   // 0x0000000141C6EB20

// 0x0000000141C6F140
void* sub_0000000141C6F140(void* pObject, void* pArg)
{
    return sub_0000000141C6EB20(sub_0000000141C6EBC0(pObject, sub_0000000141C6FDF0(pObject)), pArg);
}
