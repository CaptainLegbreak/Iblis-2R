// 0x000000014199FD10  scalar deleting destructor of a 0x28-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x141A77EE0), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_0000000141A77EE0(void* pObject);   // 0x0000000141A77EE0

// 0x000000014199FD10
void* sub_000000014199FD10(void* pObject, unsigned int nFlags)
{
    sub_0000000141A77EE0(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x28);
    }

    return pObject;
}
