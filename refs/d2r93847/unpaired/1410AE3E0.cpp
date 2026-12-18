// Scalar deleting destructor of a 0x18-byte class, written as a plain function (the compiler's ??_G cannot
// carry an address marker): resets the vtable to 0x141DA9C10 and frees the object when bit 0 of the flags is set.

struct sub_00000001410AE3E0_Object
{
    const void* pVtable;
};

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
extern const void* const g_0000000141DA9C10;   // 0x0000000141DA9C10

// 0x00000001410AE3E0
sub_00000001410AE3E0_Object* sub_00000001410AE3E0(sub_00000001410AE3E0_Object* pObject, unsigned int nFlags)
{
    pObject->pVtable = &g_0000000141DA9C10;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x18);
    }

    return pObject;
}
