// 0x00000001417ABD10  scalar deleting destructor of a 0x3F0-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x1417A6AF0), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_00000001417A6AF0(void* pObject);   // 0x00000001417A6AF0

// 0x00000001417ABD10
void* sub_00000001417ABD10(void* pObject, unsigned int nFlags)
{
    sub_00000001417A6AF0(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x3F0);
    }

    return pObject;
}
