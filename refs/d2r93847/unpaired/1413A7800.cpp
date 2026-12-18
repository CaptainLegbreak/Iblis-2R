void operator delete(void* pMemory, size_t nSize) noexcept;   // 0x00000001407E63C0

struct sub_00000001413A7800_Object
{
    char _unk0x00[0x38];
    bool bActive;                                    // +0x38
    char _unk0x39[0xF];
};

// Compiler-made scalar deleting destructor, written as a plain function: the inlined destructor clears +0x38.
// 0x00000001413A7800
sub_00000001413A7800_Object* sub_00000001413A7800(sub_00000001413A7800_Object* pObject, unsigned int nFlags)
{
    pObject->bActive = false;
    if (nFlags & 1)
    {
        operator delete(pObject, sizeof(sub_00000001413A7800_Object));
    }

    return pObject;
}
