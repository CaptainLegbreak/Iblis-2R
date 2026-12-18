// Scalar deleting destructor, written as a plain function: resets the vtables (0x141FBC848 at +0x00, the member's 0x141D46A90 at
// +0x8) and frees the 0x18-byte object when bit 0 of the flags is set.

struct sub_000000014141CC70_Object
{
    const void* pVtable;                             // +0x00
    const void* pMemberVtable;                       // +0x08
};

void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0
extern const void* const g_0000000141D46A90;   // 0x0000000141D46A90
extern const void* const g_0000000141FBC848;   // 0x0000000141FBC848

// 0x000000014141CC70
sub_000000014141CC70_Object* sub_000000014141CC70(sub_000000014141CC70_Object* pObject, unsigned int nFlags)
{
    pObject->pMemberVtable = &g_0000000141D46A90;
    pObject->pVtable = &g_0000000141FBC848;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x18);
    }

    return pObject;
}
