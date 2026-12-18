// 0x0000000141016F30  scalar deleting destructor of a 0x1C0-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x141016240), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_0000000141016240(void* pObject);   // 0x0000000141016240

// 0x0000000141016F30
void* sub_0000000141016F30(void* pObject, unsigned int nFlags)
{
    sub_0000000141016240(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x1C0);
    }

    return pObject;
}
