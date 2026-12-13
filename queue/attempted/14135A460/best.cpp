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

void sub_0000000140069E00(sub_000000014135A460_String* pString, const char* szText, unsigned long long nLength);   // 0x0000000140069E00

// 0x000000014135A460
sub_000000014135A460_String* sub_000000014135A460(sub_000000014135A460_Object* pObject)
{
    if (!pObject->tVersion.nLength)
    {
        sub_0000000140069E00(&pObject->tVersion, "0.2.0", 5);
    }

    return &pObject->tVersion;
}
