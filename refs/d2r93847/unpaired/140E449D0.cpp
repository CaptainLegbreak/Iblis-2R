// Constructor: 0x140E56AB0 builds the object from the argument (with null in front).

struct sub_0000000140E449D0_Object
{
    void* pValue;                                    // +0x00

    sub_0000000140E449D0_Object(void* pArg);
};

void sub_0000000140E56AB0(void* pAllocator, sub_0000000140E449D0_Object* pObject, void* pArg);   // 0x0000000140E56AB0

// 0x0000000140E449D0
sub_0000000140E449D0_Object::sub_0000000140E449D0_Object(void* pArg)
{
    sub_0000000140E56AB0(nullptr, this, pArg);
}
