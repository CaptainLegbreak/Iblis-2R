struct StringView_1401EB9D0
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
void* sub_00000001404C3C50(const StringView_1401EB9D0* pName);   // 0x00000001404C3C50
inline const char* Text_140D2E8C0(const char* pszName)
{
    const StringView_1401EB9D0 tName = { pszName, 12 };
    return static_cast<const char*>(sub_00000001404C3C50(&tName));
}

// The name of a character class as the party screen shows it.
// 0x0000000140D2E8C0
const char* sub_0000000140D2E8C0(int nClass)
{
    switch (nClass)
    {
    case 0:
        return Text_140D2E8C0("partycharama");
    case 6:
        return Text_140D2E8C0("partycharass");
    case 2:
        return Text_140D2E8C0("partycharnec");
    case 4:
        return Text_140D2E8C0("partycharbar");
    case 3:
        return Text_140D2E8C0("partycharpal");
    case 1:
        return Text_140D2E8C0("partycharsor");
    case 5:
        return Text_140D2E8C0("partychardru");
    case 7:
        return Text_140D2E8C0("partycharwar");
    }
    return "";
}
