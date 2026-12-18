// Scalar deleting destructor of a 0x58-byte class, written as a plain function (the compiler's ??_G cannot
// carry an address marker): resets the vtable to 0x141D9CCB8 and frees the object when bit 0 of the flags is set.

struct sub_0000000140A27520_Object
{
    const void* pVtable;
};

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
extern const void* const g_0000000141D9CCB8;   // 0x0000000141D9CCB8

// 0x0000000140A27520
sub_0000000140A27520_Object* sub_0000000140A27520(sub_0000000140A27520_Object* pObject, unsigned int nFlags)
{
    pObject->pVtable = &g_0000000141D9CCB8;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x58);
    }

    return pObject;
}
