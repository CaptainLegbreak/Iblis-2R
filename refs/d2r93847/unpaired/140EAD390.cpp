// 0x0000000140EAD390  scalar deleting destructor of a 0x410-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x140EA9920), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_0000000140EA9920(void* pObject);   // 0x0000000140EA9920

// 0x0000000140EAD390
void* sub_0000000140EAD390(void* pObject, unsigned int nFlags)
{
    sub_0000000140EA9920(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x410);
    }

    return pObject;
}
