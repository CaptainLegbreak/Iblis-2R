struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Info_141340D30 { int nId; char pad4[4]; char aName[0x28]; int nValue; unsigned short nFlags; };
struct Object_141340D30
{
    char pad0[0x38];
    int nId;
    char pad[0x40 - 0x38 - 4];
    const char* pName;
    unsigned long long nNameSize;
    char padB[0x68 - 0x40 - 0x10];
    int nValue;
    unsigned short nFlags;
};

// 0x0000000141340D30
Info_141340D30* sub_0000000141340D30(const Object_141340D30* pObject, Info_141340D30* pInfo)
{
    pInfo->nId = pObject->nId;
    sub_000000014005CDA0((String_140035890*)pInfo->aName, (const char*)pObject->pName, pObject->nNameSize);
    pInfo->nValue = pObject->nValue;
    pInfo->nFlags = pObject->nFlags;
    return pInfo;
}
