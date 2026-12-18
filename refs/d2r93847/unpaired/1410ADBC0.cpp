// 0x00000001410ADBC0  scalar deleting destructor of a 0x148-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x1410A9E90), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_00000001410A9E90(void* pObject);   // 0x00000001410A9E90

// 0x00000001410ADBC0
void* sub_00000001410ADBC0(void* pObject, unsigned int nFlags)
{
    sub_00000001410A9E90(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x148);
    }

    return pObject;
}
