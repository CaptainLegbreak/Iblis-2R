// Scalar deleting destructor, written as a plain function (the compiler's ??_G cannot carry an address marker):
// runs the destructor 0x141AE5F10 and frees the 0x50-byte object when bit 0 of the flags is set.

void sub_0000000141AE5F10(void* pObject);   // 0x0000000141AE5F10
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x0000000141A414B0
void* sub_0000000141A414B0(void* pObject, unsigned int nFlags)
{
    sub_0000000141AE5F10(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x50);
    }

    return pObject;
}
