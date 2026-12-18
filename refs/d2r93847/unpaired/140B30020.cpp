// Scalar deleting destructor, written as a plain function (the compiler's ??_G cannot carry an address marker):
// runs the destructor 0x140B2FF90 and frees the 0x1A8-byte object when bit 0 of the flags is set.

void sub_0000000140B2FF90(void* pObject);   // 0x0000000140B2FF90
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x0000000140B30020
void* sub_0000000140B30020(void* pObject, unsigned int nFlags)
{
    sub_0000000140B2FF90(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x1A8);
    }

    return pObject;
}
