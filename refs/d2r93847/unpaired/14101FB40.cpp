// 0x000000014101FB40  scalar deleting destructor of a 0x298-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x14101F710), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_000000014101F710(void* pObject);   // 0x000000014101F710

// 0x000000014101FB40
void* sub_000000014101FB40(void* pObject, unsigned int nFlags)
{
    sub_000000014101F710(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x298);
    }

    return pObject;
}
