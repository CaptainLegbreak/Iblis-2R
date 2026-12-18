// Scalar deleting destructor, written as a plain function (the compiler's ??_G cannot carry an address marker):
// runs the destructor 0x140A8C860 and frees the 0x50-byte object when bit 0 of the flags is set.

void sub_0000000140A8C860(void* pObject);   // 0x0000000140A8C860
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x0000000140A8CBF0
void* sub_0000000140A8CBF0(void* pObject, unsigned int nFlags)
{
    sub_0000000140A8C860(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x50);
    }

    return pObject;
}
