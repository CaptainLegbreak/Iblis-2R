// Constructor: 0x140945BE0 builds the object from the argument (with null in front).

struct sub_0000000140914350_Object
{
    void* pValue;                                    // +0x00

    sub_0000000140914350_Object(void* pArg);
};

void sub_0000000140945BE0(void* pAllocator, sub_0000000140914350_Object* pObject, void* pArg);   // 0x0000000140945BE0

// 0x0000000140914350
sub_0000000140914350_Object::sub_0000000140914350_Object(void* pArg)
{
    sub_0000000140945BE0(nullptr, this, pArg);
}
