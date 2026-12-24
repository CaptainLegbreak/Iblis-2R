struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Info_1412BA290 { int nId; char pad4[4]; char aName[0x28]; int nValue; unsigned short nFlags; };
struct Object_1412BA290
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

// 0x00000001412BA290
Info_1412BA290* sub_00000001412BA290(const Object_1412BA290* pObject, Info_1412BA290* pInfo)
{
    pInfo->nId = pObject->nId;
    sub_000000014005CDB0((String_1400357E0*)pInfo->aName, (const char*)pObject->pName, pObject->nNameSize);
    pInfo->nValue = pObject->nValue;
    pInfo->nFlags = pObject->nFlags;
    return pInfo;
}
