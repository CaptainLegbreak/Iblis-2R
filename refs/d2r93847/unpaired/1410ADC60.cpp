// 0x00000001410ADC60  scalar deleting destructor of a 0xD8-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x1410A9DE0), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_00000001410A9DE0(void* pObject);   // 0x00000001410A9DE0

// 0x00000001410ADC60
void* sub_00000001410ADC60(void* pObject, unsigned int nFlags)
{
    sub_00000001410A9DE0(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0xD8);
    }

    return pObject;
}
