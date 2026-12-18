// Scalar deleting destructor of a 0x18-byte class, written as a plain function (the compiler's ??_G cannot
// carry an address marker): resets the vtable to 0x141CEFE90 and frees the object when bit 0 of the flags is set.

struct sub_000000014029A2A0_Object
{
    const void* pVtable;
};

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
extern const void* const g_0000000141CEFE90;   // 0x0000000141CEFE90

// 0x000000014029A2A0
sub_000000014029A2A0_Object* sub_000000014029A2A0(sub_000000014029A2A0_Object* pObject, unsigned int nFlags)
{
    pObject->pVtable = &g_0000000141CEFE90;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x18);
    }

    return pObject;
}
