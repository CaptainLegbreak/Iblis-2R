struct StringView_1401A9400
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
void* sub_0000000140477D70(const StringView_1401A9400* pName);   // 0x0000000140477D70
inline const char* Text_140CABA70(const char* pszName)
{
    const StringView_1401A9400 tName = { pszName, 12 };
    return static_cast<const char*>(sub_0000000140477D70(&tName));
}

// The name of a character class as the party screen shows it.
// 0x0000000140CABA70
const char* sub_0000000140CABA70(int nClass)
{
    switch (nClass)
    {
    case 0:
        return Text_140CABA70("partycharama");
    case 6:
        return Text_140CABA70("partycharass");
    case 2:
        return Text_140CABA70("partycharnec");
    case 4:
        return Text_140CABA70("partycharbar");
    case 3:
        return Text_140CABA70("partycharpal");
    case 1:
        return Text_140CABA70("partycharsor");
    case 5:
        return Text_140CABA70("partychardru");
    case 7:
        return Text_140CABA70("partycharwar");
    }
    return "";
}
