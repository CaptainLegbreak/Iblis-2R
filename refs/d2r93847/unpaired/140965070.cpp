// Scalar deleting destructor, written as a plain function (the compiler's ??_G cannot carry an address marker):
// runs the destructor 0x140964410 and frees the 0x108-byte object when bit 0 of the flags is set.

void sub_0000000140964410(void* pObject);   // 0x0000000140964410
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x0000000140965070
void* sub_0000000140965070(void* pObject, unsigned int nFlags)
{
    sub_0000000140964410(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x108);
    }

    return pObject;
}
