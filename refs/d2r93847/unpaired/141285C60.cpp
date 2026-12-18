// 0x0000000141285C60  scalar deleting destructor of a 0x10-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x1412859B0), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_00000001412859B0(void* pObject);   // 0x00000001412859B0

// 0x0000000141285C60
void* sub_0000000141285C60(void* pObject, unsigned int nFlags)
{
    sub_00000001412859B0(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x10);
    }

    return pObject;
}
