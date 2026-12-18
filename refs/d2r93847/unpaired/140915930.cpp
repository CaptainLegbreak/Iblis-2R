// Constructor: 0x140948780 builds the object from the argument (with null in front).

struct sub_0000000140915930_Object
{
    void* pValue;                                    // +0x00

    sub_0000000140915930_Object(void* pArg);
};

void sub_0000000140948780(void* pAllocator, sub_0000000140915930_Object* pObject, void* pArg);   // 0x0000000140948780

// 0x0000000140915930
sub_0000000140915930_Object::sub_0000000140915930_Object(void* pArg)
{
    sub_0000000140948780(nullptr, this, pArg);
}
