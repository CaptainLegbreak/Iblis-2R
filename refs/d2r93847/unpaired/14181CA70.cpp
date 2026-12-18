// Scalar deleting destructor of a 0x8-byte class, written as a plain function (the compiler's ??_G cannot
// carry an address marker): resets the vtable to 0x14202A6C8 and frees the object when bit 0 of the flags is set.

struct sub_000000014181CA70_Object
{
    const void* pVtable;
};

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
extern const void* const g_000000014202A6C8;   // 0x000000014202A6C8

// 0x000000014181CA70
sub_000000014181CA70_Object* sub_000000014181CA70(sub_000000014181CA70_Object* pObject, unsigned int nFlags)
{
    pObject->pVtable = &g_000000014202A6C8;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x8);
    }

    return pObject;
}
