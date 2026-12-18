// Scalar deleting destructor of a 0x8-byte class, written as a plain function (the compiler's ??_G cannot
// carry an address marker): resets the vtable to 0x14206EB60 and frees the object when bit 0 of the flags is set.

struct sub_000000014199FD50_Object
{
    const void* pVtable;
};

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
extern const void* const g_000000014206EB60;   // 0x000000014206EB60

// 0x000000014199FD50
sub_000000014199FD50_Object* sub_000000014199FD50(sub_000000014199FD50_Object* pObject, unsigned int nFlags)
{
    pObject->pVtable = &g_000000014206EB60;
    if (nFlags & 1)
    {
        operator delete(pObject, 0x8);
    }

    return pObject;
}
