// Scalar deleting destructor, written as a plain function: resets the vtables (0x141E1FAA8 at +0x00, the member's 0x141E03190 at
// +0x10) and frees the 0x28-byte object when bit 0 of the flags is set.

struct sub_000000014141D020_Object
{
    const void* pVtable;                             // +0x00
    char _unk0x08[0x8];
    const void* pMemberVtable;                       // +0x10
};

void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0
extern const void* const g_0000000141E03190;   // 0x0000000141E03190
extern const void* const g_0000000141E1FAA8;   // 0x0000000141E1FAA8

// 0x000000014141D020
sub_000000014141D020_Object* sub_000000014141D020(sub_000000014141D020_Object* pObject, unsigned int nFlags)
{
    pObject->pMemberVtable = &g_0000000141E03190;
    pObject->pVtable = &g_0000000141E1FAA8;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x28);
    }

    return pObject;
}
