// A shared text, after its count and length.
struct StringData_0000000140F047C0
{
    char unk0x00[0x10];
    int nCapacity;   // 0x10: negative when the characters live elsewhere
    char unk0x14[0x0C];
    char aInline[0x08];   // 0x20: the characters, or the address of them
};
inline const char* Chars_0000000140F047C0(const StringData_0000000140F047C0* pData)
{
    return pData->nCapacity < 0 ? *(const char* const*)pData->aInline : pData->aInline;
}
struct Ref
{
    StringData_0000000140F047C0* pData;
};
void sub_0000000140773EC0(Ref* self);   // 0x0000000140773EC0
void sub_000000014077F0A0(const char* sz);   // 0x000000014077F0A0
struct String_140773B60;
void sub_0000000140773B60(String_140773B60** ppString);   // 0x0000000140773B60

struct Named_140F04610
{
    unsigned char pad00[0x14];
    unsigned short nFlags;                  // 0x14
    unsigned char pad16[0x68 - 0x16];
    Ref t68;                                // 0x68
    Ref t70;                                // 0x70
    unsigned char pad78[8];
    Ref t80;                                // 0x80
    unsigned char pad88[8];
    Ref t90;                                // 0x90
    unsigned char pad98[8];
    Ref tA0;                                // 0xA0
};
static inline bool Fix68_140F04610(Named_140F04610* pThis)
{
    Ref* pText = &pThis->t68;
    if (pText->pData)
    {
        const char* sz = Chars_0000000140F047C0(pText->pData);
        if (sz && *sz)
        {
            sub_0000000140773EC0(pText);
            sub_000000014077F0A0(Chars_0000000140F047C0(pText->pData));
            sub_0000000140773B60((String_140773B60**)pText);
        }
    }
    return true;
}
static inline bool FixA0_140F04610(Named_140F04610* pThis)
{
    Ref* pText = &pThis->tA0;
    if (pText->pData)
    {
        const char* sz = Chars_0000000140F047C0(pText->pData);
        if (sz && *sz)
        {
            sub_0000000140773EC0(pText);
            sub_000000014077F0A0(Chars_0000000140F047C0(pText->pData));
            sub_0000000140773B60((String_140773B60**)pText);
        }
    }
    return true;
}
static inline bool Fix70_140F04610(Named_140F04610* pThis)
{
    Ref* pText = &pThis->t70;
    if (pText->pData)
    {
        const char* sz = Chars_0000000140F047C0(pText->pData);
        if (sz && *sz)
        {
            sub_0000000140773EC0(pText);
            sub_000000014077F0A0(Chars_0000000140F047C0(pText->pData));
            sub_0000000140773B60((String_140773B60**)pText);
        }
    }
    return true;
}
static inline bool Fix80_140F04610(Named_140F04610* pThis)
{
    Ref* pText = &pThis->t80;
    if (pText->pData)
    {
        const char* sz = Chars_0000000140F047C0(pText->pData);
        if (sz && *sz)
        {
            sub_0000000140773EC0(pText);
            sub_000000014077F0A0(Chars_0000000140F047C0(pText->pData));
            sub_0000000140773B60((String_140773B60**)pText);
        }
    }
    return true;
}
static inline bool Fix90_140F04610(Named_140F04610* pThis)
{
    Ref* pText = &pThis->t90;
    if (pText->pData)
    {
        const char* sz = Chars_0000000140F047C0(pText->pData);
        if (sz && *sz)
        {
            sub_0000000140773EC0(pText);
            sub_000000014077F0A0(Chars_0000000140F047C0(pText->pData));
            sub_0000000140773B60((String_140773B60**)pText);
        }
    }
    return true;
}
// Puts the paths of a thing in order, each in place.
// 0x0000000140F04610
bool sub_0000000140F04610(Named_140F04610* pNamed)
{
    pNamed->nFlags &= ~8;
    Fix68_140F04610(pNamed);
    FixA0_140F04610(pNamed);
    Fix70_140F04610(pNamed);
    Fix80_140F04610(pNamed);
    Fix90_140F04610(pNamed);
    return true;
}
