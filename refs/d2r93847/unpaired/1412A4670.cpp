// Scalar deleting destructor of a 0x58-byte class, written as a plain function (the compiler's ??_G cannot
// carry an address marker): resets the vtable to 0x141F988C0 and frees the object when bit 0 of the flags is set.

struct sub_00000001412A4670_Object
{
    const void* pVtable;
};

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
extern const void* const g_0000000141F988C0;   // 0x0000000141F988C0

// 0x00000001412A4670
sub_00000001412A4670_Object* sub_00000001412A4670(sub_00000001412A4670_Object* pObject, unsigned int nFlags)
{
    pObject->pVtable = &g_0000000141F988C0;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x58);
    }

    return pObject;
}
