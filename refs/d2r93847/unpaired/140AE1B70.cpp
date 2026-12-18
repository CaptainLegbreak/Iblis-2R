// Scalar deleting destructor, written as a plain function (the compiler's ??_G cannot carry an address marker):
// runs the destructor 0x140AE1680 and frees the 0x198-byte object when bit 0 of the flags is set.

void sub_0000000140AE1680(void* pObject);   // 0x0000000140AE1680
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x0000000140AE1B70
void* sub_0000000140AE1B70(void* pObject, unsigned int nFlags)
{
    sub_0000000140AE1680(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x198);
    }

    return pObject;
}
