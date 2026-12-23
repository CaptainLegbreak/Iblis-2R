struct sub_000000014135A460_String
{
    const char* szText;
    unsigned long long nLength;
};

struct sub_000000014135A460_Object
{
    char _00[0x20];
    sub_000000014135A460_String tVersion;
};

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
};

// 0x000000014135A460
sub_000000014135A460_String* sub_000000014135A460(sub_000000014135A460_Object* pObject)
{
    if (!pObject->tVersion.nLength)
    {
        ((String_140035890*)(&pObject->tVersion))->assign("0.2.0", 5);
    }

    return &pObject->tVersion;
}
