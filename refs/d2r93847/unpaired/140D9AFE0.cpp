// Constructor: 0x140E12240 builds the object from the argument (with null in front).

struct sub_0000000140D9AFE0_Object
{
    void* pValue;                                    // +0x00

    sub_0000000140D9AFE0_Object(void* pArg);
};

void sub_0000000140E12240(void* pAllocator, sub_0000000140D9AFE0_Object* pObject, void* pArg);   // 0x0000000140E12240

// 0x0000000140D9AFE0
sub_0000000140D9AFE0_Object::sub_0000000140D9AFE0_Object(void* pArg)
{
    sub_0000000140E12240(nullptr, this, pArg);
}
