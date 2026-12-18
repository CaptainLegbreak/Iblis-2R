// 0x0000000141150990  scalar deleting destructor of a 0x18-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x1412221D0), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_00000001412221D0(void* pObject);   // 0x00000001412221D0

// 0x0000000141150990
void* sub_0000000141150990(void* pObject, unsigned int nFlags)
{
    sub_00000001412221D0(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x18);
    }

    return pObject;
}
