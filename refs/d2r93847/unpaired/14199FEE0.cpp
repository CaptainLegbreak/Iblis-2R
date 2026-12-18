// 0x000000014199FEE0  scalar deleting destructor of a 0x120-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x1419A4280), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_00000001419A4280(void* pObject);   // 0x00000001419A4280

// 0x000000014199FEE0
void* sub_000000014199FEE0(void* pObject, unsigned int nFlags)
{
    sub_00000001419A4280(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x120);
    }

    return pObject;
}
