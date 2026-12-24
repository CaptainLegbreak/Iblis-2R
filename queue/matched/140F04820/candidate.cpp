// If the text field holds a non-empty string, makes it writable, hands its characters on, and settles it again.
struct StringData_0000000140F04820
{
    char unk0x00[0x10];
    int nCapacity;   // 0x10: negative when the characters live on the heap
    char unk0x14[0x0C];
    char aInline[0x08];   // 0x20: the characters, or the heap pointer to them
};

inline const char* Chars_0000000140F04820(StringData_0000000140F04820* pData)
{
    const char* sz = pData->aInline;
    if (pData->nCapacity < 0)
    {
        sz = *(const char* const*)sz;
    }
    return sz;
}

struct Ref
{
    StringData_0000000140F04820* pData;
};

struct Owner_0000000140F04820
{
    char unk0x00[0x70];
    Ref tText;   // 0x70
};

void sub_0000000140773EC0(Ref* self);   // 0x0000000140773EC0
void sub_000000014077F0A0(const char* sz);   // 0x000000014077F0A0
struct String_140773B60;
void sub_0000000140773B60(String_140773B60** ppString);   // 0x0000000140773B60

// 0x0000000140F04820
bool sub_0000000140F04820(Owner_0000000140F04820* pThis)
{
    Ref* pText = &pThis->tText;
    if (pText->pData)
    {
        const char* sz = Chars_0000000140F04820(pText->pData);
        if (sz && *sz)
        {
            sub_0000000140773EC0(pText);
            sub_000000014077F0A0(Chars_0000000140F04820(pText->pData));
            sub_0000000140773B60((String_140773B60**)pText);
        }
    }
    return true;
}
