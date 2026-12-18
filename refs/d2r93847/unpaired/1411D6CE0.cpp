typedef void (*sub_00000001411D6CE0_FreeFunc)(void* pMemory);

void sub_00000001411E4A00(void* pMember, void* pArg);   // 0x00000001411E4A00
extern sub_00000001411D6CE0_FreeFunc g_00000001428867E8;   // 0x00000001428867E8

// 0x00000001411D6CE0
void sub_00000001411D6CE0(char* pObject)
{
    if (pObject)
    {
        sub_00000001411E4A00(pObject + 0x10, nullptr);
        g_00000001428867E8(pObject);
    }
}
