// Scalar deleting destructor of a 0x8-byte class, written as a plain function (the compiler's ??_G cannot
// carry an address marker): resets the vtable to 0x14207C370 and frees the object when bit 0 of the flags is set.

struct sub_0000000141A22AB0_Object
{
    const void* pVtable;
};

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
extern const void* const g_000000014207C370;   // 0x000000014207C370

// 0x0000000141A22AB0
sub_0000000141A22AB0_Object* sub_0000000141A22AB0(sub_0000000141A22AB0_Object* pObject, unsigned int nFlags)
{
    pObject->pVtable = &g_000000014207C370;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x8);
    }

    return pObject;
}
