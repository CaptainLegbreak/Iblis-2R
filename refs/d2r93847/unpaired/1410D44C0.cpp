// 0x00000001410D44C0  scalar deleting destructor of a 0x68-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x1410D0340), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_00000001410D0340(void* pObject);   // 0x00000001410D0340

// 0x00000001410D44C0
void* sub_00000001410D44C0(void* pObject, unsigned int nFlags)
{
    sub_00000001410D0340(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x68);
    }

    return pObject;
}
