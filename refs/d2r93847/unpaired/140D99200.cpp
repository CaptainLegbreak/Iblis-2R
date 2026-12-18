// Constructor: 0x140E02BE0 builds the object from the argument (with null in front).

struct sub_0000000140D99200_Object
{
    void* pValue;                                    // +0x00

    sub_0000000140D99200_Object(void* pArg);
};

void sub_0000000140E02BE0(void* pAllocator, sub_0000000140D99200_Object* pObject, void* pArg);   // 0x0000000140E02BE0

// 0x0000000140D99200
sub_0000000140D99200_Object::sub_0000000140D99200_Object(void* pArg)
{
    sub_0000000140E02BE0(nullptr, this, pArg);
}
