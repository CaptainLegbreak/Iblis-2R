// 0x000000014100D180  scalar deleting destructor of a 0x200-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x14100BFB0), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_000000014100BFB0(void* pObject);   // 0x000000014100BFB0

// 0x000000014100D180
void* sub_000000014100D180(void* pObject, unsigned int nFlags)
{
    sub_000000014100BFB0(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x200);
    }

    return pObject;
}
