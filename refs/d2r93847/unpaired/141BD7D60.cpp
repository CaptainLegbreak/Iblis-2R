// Scalar deleting destructor of a 0x178-byte class, written as a plain function (the compiler's ??_G cannot
// carry an address marker): resets the vtable to 0x1420CF2C8 and frees the object when bit 0 of the flags is set.

struct sub_0000000141BD7D60_Object
{
    const void* pVtable;
};

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
extern const void* const g_00000001420CF2C8;   // 0x00000001420CF2C8

// 0x0000000141BD7D60
sub_0000000141BD7D60_Object* sub_0000000141BD7D60(sub_0000000141BD7D60_Object* pObject, unsigned int nFlags)
{
    pObject->pVtable = &g_00000001420CF2C8;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x178);
    }

    return pObject;
}
