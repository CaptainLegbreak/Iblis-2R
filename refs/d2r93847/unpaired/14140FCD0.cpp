// 0x000000014140FCD0  scalar deleting destructor of a 0x180-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x14140FC20), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_000000014140FC20(void* pObject);   // 0x000000014140FC20

// 0x000000014140FCD0
void* sub_000000014140FCD0(void* pObject, unsigned int nFlags)
{
    sub_000000014140FC20(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x180);
    }

    return pObject;
}
