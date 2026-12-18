// Scalar deleting destructor of a 0x20-byte class, written as a plain function (the compiler's ??_G cannot
// carry an address marker): resets the vtable to 0x141E7AD20 and frees the object when bit 0 of the flags is set.

struct sub_0000000141167A20_Object
{
    const void* pVtable;
};

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
extern const void* const g_0000000141E7AD20;   // 0x0000000141E7AD20

// 0x0000000141167A20
sub_0000000141167A20_Object* sub_0000000141167A20(sub_0000000141167A20_Object* pObject, unsigned int nFlags)
{
    pObject->pVtable = &g_0000000141E7AD20;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x20);
    }

    return pObject;
}
