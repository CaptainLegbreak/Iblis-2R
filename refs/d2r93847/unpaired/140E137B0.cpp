// 0x0000000140E137B0  scalar deleting destructor of a 0x40-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x140DFF850), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_0000000140DFF850(void* pObject);   // 0x0000000140DFF850

// 0x0000000140E137B0
void* sub_0000000140E137B0(void* pObject, unsigned int nFlags)
{
    sub_0000000140DFF850(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x40);
    }

    return pObject;
}
