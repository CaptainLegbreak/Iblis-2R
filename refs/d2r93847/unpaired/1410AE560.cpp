// 0x00000001410AE560  scalar deleting destructor of a 0x1E0-byte class
// Written as a plain function (the compiler's ??_G cannot carry an address marker): runs the destructor
// (0x1410AA770), then frees the object when bit 0 of the flags is set.

typedef unsigned long long size_t;

void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0
void sub_00000001410AA770(void* pObject);   // 0x00000001410AA770

// 0x00000001410AE560
void* sub_00000001410AE560(void* pObject, unsigned int nFlags)
{
    sub_00000001410AA770(pObject);
    if (nFlags & 1)
    {
        operator delete(pObject, 0x1E0);
    }

    return pObject;
}
