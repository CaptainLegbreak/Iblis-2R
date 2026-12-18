// Constructor: 0x140E10260 builds the object from the argument (with null in front).

struct sub_0000000140D9AB90_Object
{
    void* pValue;                                    // +0x00

    sub_0000000140D9AB90_Object(void* pArg);
};

void sub_0000000140E10260(void* pAllocator, sub_0000000140D9AB90_Object* pObject, void* pArg);   // 0x0000000140E10260

// 0x0000000140D9AB90
sub_0000000140D9AB90_Object::sub_0000000140D9AB90_Object(void* pArg)
{
    sub_0000000140E10260(nullptr, this, pArg);
}
