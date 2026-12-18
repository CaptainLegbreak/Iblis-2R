// 0x0000000140EAD590  scalar deleting destructor of a 0x610-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x140EAA100), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_0000000140EAA100(void* pObject);   // 0x0000000140EAA100

// 0x0000000140EAD590
void* sub_0000000140EAD590(void* pObject, unsigned int nFlags)
{
    sub_0000000140EAA100(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x610);
    }

    return pObject;
}
