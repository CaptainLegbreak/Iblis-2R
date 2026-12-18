// Constructor: 0x140E07F30 builds the object from the argument (with null in front).

struct sub_0000000140D999C0_Object
{
    void* pValue;                                    // +0x00

    sub_0000000140D999C0_Object(void* pArg);
};

void sub_0000000140E07F30(void* pAllocator, sub_0000000140D999C0_Object* pObject, void* pArg);   // 0x0000000140E07F30

// 0x0000000140D999C0
sub_0000000140D999C0_Object::sub_0000000140D999C0_Object(void* pArg)
{
    sub_0000000140E07F30(nullptr, this, pArg);
}
