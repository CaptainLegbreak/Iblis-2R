// 0x000000014139BC00  scalar deleting destructor of a 0x50CFA0-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x14139A690), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_000000014139A690(void* pObject);   // 0x000000014139A690

// 0x000000014139BC00
void* sub_000000014139BC00(void* pObject, unsigned int nFlags)
{
    sub_000000014139A690(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x50CFA0);
    }

    return pObject;
}
