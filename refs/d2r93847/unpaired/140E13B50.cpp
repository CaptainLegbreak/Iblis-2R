// 0x0000000140E13B50  scalar deleting destructor of a 0x1F0-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x140E01930), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_0000000140E01930(void* pObject);   // 0x0000000140E01930

// 0x0000000140E13B50
void* sub_0000000140E13B50(void* pObject, unsigned int nFlags)
{
    sub_0000000140E01930(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x1F0);
    }

    return pObject;
}
