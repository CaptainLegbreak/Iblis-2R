// Scalar deleting destructor, written as a plain function (the compiler's ??_G cannot carry an address marker):
// runs the destructor 0x141A41070 and frees the 0x58-byte object when bit 0 of the flags is set.

void sub_0000000141A41070(void* pObject);   // 0x0000000141A41070
void operator delete(void* pMemory, unsigned long long nSize) noexcept;   // 0x00000001407E63C0

// 0x0000000141A41630
void* sub_0000000141A41630(void* pObject, unsigned int nFlags)
{
    sub_0000000141A41070(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x58);
    }

    return pObject;
}
