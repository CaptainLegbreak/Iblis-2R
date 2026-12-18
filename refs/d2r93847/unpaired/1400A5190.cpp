// Scalar deleting destructor of a 0x38-byte class, written as a plain function (the compiler's ??_G cannot
// carry an address marker): resets the vtable to 0x141E32508 and frees the object when bit 0 of the flags is set.

struct sub_00000001400A5190_Object
{
    const void* pVtable;
};

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
extern const void* const g_0000000141E32508;   // 0x0000000141E32508

// 0x00000001400A5190
sub_00000001400A5190_Object* sub_00000001400A5190(sub_00000001400A5190_Object* pObject, unsigned int nFlags)
{
    pObject->pVtable = &g_0000000141E32508;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x38);
    }

    return pObject;
}
