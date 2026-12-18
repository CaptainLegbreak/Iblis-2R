// Scalar deleting destructor, written as a plain function (the compiler's ??_G cannot carry an address marker):
// runs the destructor 0x1402EA980 and frees the 0x48-byte object when bit 0 of the flags is set.

void sub_00000001402EA980(void* pObject);   // 0x00000001402EA980
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x00000001402EAAE0
void* sub_00000001402EAAE0(void* pObject, unsigned int nFlags)
{
    sub_00000001402EA980(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x48);
    }

    return pObject;
}
