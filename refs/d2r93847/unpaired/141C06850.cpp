// Constructor: 0x141C06640 builds the object from the source.

struct sub_0000000141C06850_Object
{
    void* pValue;                                    // +0x00

    sub_0000000141C06850_Object(void* pSource);
};

void sub_0000000141C06640(void* pSource, sub_0000000141C06850_Object* pObject);   // 0x0000000141C06640

// 0x0000000141C06850
sub_0000000141C06850_Object::sub_0000000141C06850_Object(void* pSource)
{
    sub_0000000141C06640(pSource, this);
}
