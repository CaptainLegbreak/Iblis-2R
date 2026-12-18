// 0x00000001418F7420  scalar deleting destructor of a 0xD0-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x1418F6FB0), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_00000001418F6FB0(void* pObject);   // 0x00000001418F6FB0

// 0x00000001418F7420
void* sub_00000001418F7420(void* pObject, unsigned int nFlags)
{
    sub_00000001418F6FB0(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0xD0);
    }

    return pObject;
}
