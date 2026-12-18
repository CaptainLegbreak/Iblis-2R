// Constructor: the source object's first virtual function fills the new object.

struct sub_0000000141BC2AD0_Object;

struct sub_0000000141BC2AD0_Source
{
    virtual void Virtual0(sub_0000000141BC2AD0_Object* pObject);
};

struct sub_0000000141BC2AD0_Object
{
    void* pValue;                                    // +0x00

    sub_0000000141BC2AD0_Object(sub_0000000141BC2AD0_Source* pSource);
};

// 0x0000000141BC2AD0
sub_0000000141BC2AD0_Object::sub_0000000141BC2AD0_Object(sub_0000000141BC2AD0_Source* pSource)
{
    pSource->Virtual0(this);
}
