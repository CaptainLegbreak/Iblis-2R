struct D2UnknownStrc
{
    char unk0x00[0x08];
    unsigned short wFlags;                  // 0x08
    char szInline[0x18 - 0x0A];             // 0x0A
    const char* pExternal;                  // 0x18
};

// 0x0000000140A47850
const char* sub_0000000140A47850(D2UnknownStrc* pThis)
{
    const unsigned short wFlags = pThis->wFlags;
    if (wFlags & 0x11)
        return nullptr;
    if (wFlags & 2)
        return pThis->szInline;
    return pThis->pExternal;
}
