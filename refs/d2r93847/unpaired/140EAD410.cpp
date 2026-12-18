// 0x0000000140EAD410  scalar deleting destructor of a 0x5E8-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x140EA9B00), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_0000000140EA9B00(void* pObject);   // 0x0000000140EA9B00

// 0x0000000140EAD410
void* sub_0000000140EAD410(void* pObject, unsigned int nFlags)
{
    sub_0000000140EA9B00(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x5E8);
    }

    return pObject;
}
