struct sub_00000001412D1640_String
{
    const char* szText;
    unsigned long long nLength;
};

struct sub_00000001412D1640_Object
{
    char _00[0x20];
    sub_00000001412D1640_String tVersion;
};

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
};

// 0x00000001412D1640
sub_00000001412D1640_String* sub_00000001412D1640(sub_00000001412D1640_Object* pObject)
{
    if (!pObject->tVersion.nLength)
    {
        ((String_1400357E0*)(&pObject->tVersion))->assign("0.2.0", 5);
    }

    return &pObject->tVersion;
}
