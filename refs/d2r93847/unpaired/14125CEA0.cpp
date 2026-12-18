// Scalar deleting destructor of a 0x10-byte class, written as a plain function (the compiler's ??_G cannot
// carry an address marker): resets the vtable to 0x141EA4E68 and frees the object when bit 0 of the flags is set.

struct sub_000000014125CEA0_Object
{
    const void* pVtable;
};

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
extern const void* const g_0000000141EA4E68;   // 0x0000000141EA4E68

// 0x000000014125CEA0
sub_000000014125CEA0_Object* sub_000000014125CEA0(sub_000000014125CEA0_Object* pObject, unsigned int nFlags)
{
    pObject->pVtable = &g_0000000141EA4E68;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x10);
    }

    return pObject;
}
