// 0x000000014100D2F0  scalar deleting destructor of a 0x150-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x14100C4A0), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_000000014100C4A0(void* pObject);   // 0x000000014100C4A0

// 0x000000014100D2F0
void* sub_000000014100D2F0(void* pObject, unsigned int nFlags)
{
    sub_000000014100C4A0(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x150);
    }

    return pObject;
}
