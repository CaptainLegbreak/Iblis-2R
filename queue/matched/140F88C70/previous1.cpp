// If the text field holds a non-empty string, makes it writable, hands its characters on, and settles it again.
struct StringData_0000000140F88AF0
{
    char unk0x00[0x10];
    int nCapacity;   // 0x10: negative when the characters live on the heap
    char unk0x14[0x0C];
    char aInline[0x08];   // 0x20: the characters, or the heap pointer to them
};

inline const char* Chars_0000000140F88AF0(StringData_0000000140F88AF0* pData)
{
    const char* sz = pData->aInline;
    if (pData->nCapacity < 0)
    {
        sz = *(const char* const*)sz;
    }
    return sz;
}

struct String_0000000140F88AF0
{
    StringData_0000000140F88AF0* pData;
};

struct Owner_0000000140F88C70
{
    char unk0x00[0x88];
    String_0000000140F88AF0 tText;   // 0x88
};

void sub_00000001407E4FE0(String_0000000140F88AF0* pString);   // 0x00000001407E4FE0
void sub_00000001407F01C0(const char* sz);   // 0x00000001407F01C0
void sub_00000001407E4C80(String_0000000140F88AF0* pString);   // 0x00000001407E4C80

// 0x0000000140F88C70
bool sub_0000000140F88C70(Owner_0000000140F88C70* pThis)
{
    String_0000000140F88AF0* pText = &pThis->tText;
    if (pText->pData)
    {
        const char* sz = Chars_0000000140F88AF0(pText->pData);
        if (sz && *sz)
        {
            sub_00000001407E4FE0(pText);
            sub_00000001407F01C0(Chars_0000000140F88AF0(pText->pData));
            sub_00000001407E4C80(pText);
        }
    }
    return true;
}
