// 0x000000014199FBC0  scalar deleting destructor of a 0x28-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x141ABF610), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_0000000141ABF610(void* pObject);   // 0x0000000141ABF610

// 0x000000014199FBC0
void* sub_000000014199FBC0(void* pObject, unsigned int nFlags)
{
    sub_0000000141ABF610(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x28);
    }

    return pObject;
}
