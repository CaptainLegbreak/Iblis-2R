// Constructor: 0x140E0BE80 builds the object from the argument (with null in front).

struct sub_0000000140D9A550_Object
{
    void* pValue;                                    // +0x00

    sub_0000000140D9A550_Object(void* pArg);
};

void sub_0000000140E0BE80(void* pAllocator, sub_0000000140D9A550_Object* pObject, void* pArg);   // 0x0000000140E0BE80

// 0x0000000140D9A550
sub_0000000140D9A550_Object::sub_0000000140D9A550_Object(void* pArg)
{
    sub_0000000140E0BE80(nullptr, this, pArg);
}
