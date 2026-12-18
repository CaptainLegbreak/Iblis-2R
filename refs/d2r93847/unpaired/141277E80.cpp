// 0x0000000141277E80  scalar deleting destructor of a 0x280-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x141277C00), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_0000000141277C00(void* pObject);   // 0x0000000141277C00

// 0x0000000141277E80
void* sub_0000000141277E80(void* pObject, unsigned int nFlags)
{
    sub_0000000141277C00(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x280);
    }

    return pObject;
}
