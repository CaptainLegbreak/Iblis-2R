// Constructor: 0x140E0FC00 builds the object from the argument (with null in front).

struct sub_0000000140D9AAB0_Object
{
    void* pValue;                                    // +0x00

    sub_0000000140D9AAB0_Object(void* pArg);
};

void sub_0000000140E0FC00(void* pAllocator, sub_0000000140D9AAB0_Object* pObject, void* pArg);   // 0x0000000140E0FC00

// 0x0000000140D9AAB0
sub_0000000140D9AAB0_Object::sub_0000000140D9AAB0_Object(void* pArg)
{
    sub_0000000140E0FC00(nullptr, this, pArg);
}
