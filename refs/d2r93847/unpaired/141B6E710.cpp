// Scalar deleting destructor, written as a plain function (the compiler's ??_G cannot carry an address marker):
// runs the destructor 0x141B6E2F0 and frees the 0xD8-byte object when bit 0 of the flags is set.

void sub_0000000141B6E2F0(void* pObject);   // 0x0000000141B6E2F0
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x0000000141B6E710
void* sub_0000000141B6E710(void* pObject, unsigned int nFlags)
{
    sub_0000000141B6E2F0(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0xD8);
    }

    return pObject;
}
