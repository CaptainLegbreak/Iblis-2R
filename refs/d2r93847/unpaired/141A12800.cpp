// 0x0000000141A12800  scalar deleting destructor of a 0x428-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x141A0D6F0), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_0000000141A0D6F0(void* pObject);   // 0x0000000141A0D6F0

// 0x0000000141A12800
void* sub_0000000141A12800(void* pObject, unsigned int nFlags)
{
    sub_0000000141A0D6F0(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x428);
    }

    return pObject;
}
