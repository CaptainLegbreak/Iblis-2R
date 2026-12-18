// Destroys the object (0x1411F98C0) and frees it through the allocator hook at 0x1428867E8, when there is one.

typedef void (*sub_00000001411F89A0_Free)(void* pMemory);

void sub_00000001411F98C0(void* pObject);   // 0x00000001411F98C0
extern sub_00000001411F89A0_Free g_00000001428867E8;   // 0x00000001428867E8

// 0x00000001411F89A0
void sub_00000001411F89A0(void* pObject)
{
    if (pObject)
    {
        sub_00000001411F98C0(pObject);
        g_00000001428867E8(pObject);
    }
}
