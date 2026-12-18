// Scalar deleting destructor, written as a plain function (the compiler's ??_G cannot carry an address marker):
// runs the destructor 0x140A77FE0 and frees the 0x168-byte object when bit 0 of the flags is set.

void sub_0000000140A77FE0(void* pObject);   // 0x0000000140A77FE0
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x0000000140A78750
void* sub_0000000140A78750(void* pObject, unsigned int nFlags)
{
    sub_0000000140A77FE0(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x168);
    }

    return pObject;
}
