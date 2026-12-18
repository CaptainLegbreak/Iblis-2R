// 0x000000014103A5D0  scalar deleting destructor of a 0x380-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x14103A2D0), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_000000014103A2D0(void* pObject);   // 0x000000014103A2D0

// 0x000000014103A5D0
void* sub_000000014103A5D0(void* pObject, unsigned int nFlags)
{
    sub_000000014103A2D0(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x380);
    }

    return pObject;
}
