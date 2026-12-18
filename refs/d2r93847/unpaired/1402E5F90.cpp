// Scalar deleting destructor, written as a plain function (the compiler's ??_G cannot carry an address marker):
// runs the destructor 0x1402E5C80 and frees the 0x140-byte object when bit 0 of the flags is set.

void sub_00000001402E5C80(void* pObject);   // 0x00000001402E5C80
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x00000001402E5F90
void* sub_00000001402E5F90(void* pObject, unsigned int nFlags)
{
    sub_00000001402E5C80(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x140);
    }

    return pObject;
}
