// Constructor: 0x141C063C0 builds the object from the source.

struct sub_0000000141C06830_Object
{
    void* pValue;                                    // +0x00

    sub_0000000141C06830_Object(void* pSource);
};

void sub_0000000141C063C0(void* pSource, sub_0000000141C06830_Object* pObject);   // 0x0000000141C063C0

// 0x0000000141C06830
sub_0000000141C06830_Object::sub_0000000141C06830_Object(void* pSource)
{
    sub_0000000141C063C0(pSource, this);
}
