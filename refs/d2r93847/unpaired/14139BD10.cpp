// Scalar deleting destructor of a 0x8-byte class, written as a plain function (the compiler's ??_G cannot
// carry an address marker): resets the vtable to 0x141FBC918 and frees the object when bit 0 of the flags is set.

struct sub_000000014139BD10_Object
{
    const void* pVtable;
};

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
extern const void* const g_0000000141FBC918;   // 0x0000000141FBC918

// 0x000000014139BD10
sub_000000014139BD10_Object* sub_000000014139BD10(sub_000000014139BD10_Object* pObject, unsigned int nFlags)
{
    pObject->pVtable = &g_0000000141FBC918;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x8);
    }

    return pObject;
}
