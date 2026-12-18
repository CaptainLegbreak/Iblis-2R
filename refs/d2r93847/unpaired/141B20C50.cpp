// Scalar deleting destructor of a 0x10-byte class, written as a plain function (the compiler's ??_G cannot
// carry an address marker): resets the vtable to 0x1420BDB38 and frees the object when bit 0 of the flags is set.

struct sub_0000000141B20C50_Object
{
    const void* pVtable;
};

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
extern const void* const g_00000001420BDB38;   // 0x00000001420BDB38

// 0x0000000141B20C50
sub_0000000141B20C50_Object* sub_0000000141B20C50(sub_0000000141B20C50_Object* pObject, unsigned int nFlags)
{
    pObject->pVtable = &g_00000001420BDB38;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x10);
    }

    return pObject;
}
