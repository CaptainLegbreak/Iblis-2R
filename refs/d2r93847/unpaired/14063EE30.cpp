// Scalar deleting destructor of a 0x8-byte class, written as a plain function (the compiler's ??_G cannot
// carry an address marker): resets the vtable to 0x141D46A90 and frees the object when bit 0 of the flags is set.

struct sub_000000014063EE30_Object
{
    const void* pVtable;
};

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
extern const void* const g_0000000141D46A90;   // 0x0000000141D46A90

// 0x000000014063EE30
sub_000000014063EE30_Object* sub_000000014063EE30(sub_000000014063EE30_Object* pObject, unsigned int nFlags)
{
    pObject->pVtable = &g_0000000141D46A90;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x8);
    }

    return pObject;
}
