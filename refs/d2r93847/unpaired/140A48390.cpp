// Scalar deleting destructor of a 0x40-byte class, written as a plain function (the compiler's ??_G cannot
// carry an address marker): resets the vtable to 0x141DA1130 and frees the object when bit 0 of the flags is set.

struct sub_0000000140A48390_Object
{
    const void* pVtable;
};

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
extern const void* const g_0000000141DA1130;   // 0x0000000141DA1130

// 0x0000000140A48390
sub_0000000140A48390_Object* sub_0000000140A48390(sub_0000000140A48390_Object* pObject, unsigned int nFlags)
{
    pObject->pVtable = &g_0000000141DA1130;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x40);
    }

    return pObject;
}
