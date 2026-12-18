// 0x000000014183AB10  scalar deleting destructor of a 0x98-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x14183A670), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_000000014183A670(void* pObject);   // 0x000000014183A670

// 0x000000014183AB10
void* sub_000000014183AB10(void* pObject, unsigned int nFlags)
{
    sub_000000014183A670(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x98);
    }

    return pObject;
}
