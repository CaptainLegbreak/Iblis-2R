// 0x00000001410D4830  scalar deleting destructor of a 0x100-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x1410D0640), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_00000001410D0640(void* pObject);   // 0x00000001410D0640

// 0x00000001410D4830
void* sub_00000001410D4830(void* pObject, unsigned int nFlags)
{
    sub_00000001410D0640(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x100);
    }

    return pObject;
}
