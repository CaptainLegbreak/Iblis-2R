struct sub_00000001405533A0_Object;

void sub_0000000140111C30(sub_00000001405533A0_Object* pObject, const sub_00000001405533A0_Object* pSource);   // 0x0000000140111C30
void sub_000000014057C900(void* pMember, const void* pSource);   // 0x000000014057C900

struct sub_00000001405533A0_Object
{
    unsigned char aUnknown00[0xB8];
    unsigned char nState;
    unsigned char aUnknownB9[7];
    unsigned char aMember[8];

    sub_00000001405533A0_Object& sub_00000001405533A0(const sub_00000001405533A0_Object& source);
};

// 0x00000001405533A0
sub_00000001405533A0_Object& sub_00000001405533A0_Object::sub_00000001405533A0(const sub_00000001405533A0_Object& source)
{
    sub_0000000140111C30(this, &source);
    nState = source.nState;
    sub_000000014057C900(aMember, source.aMember);
    return *this;
}
