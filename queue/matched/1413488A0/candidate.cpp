struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Info_1413488A0 { int nId; char pad4[4]; char aName[0x28]; int nValue; unsigned short nFlags; };
struct Object_1413488A0
{
    char pad0[0x30];
    int nId;
    char pad[0x38 - 0x30 - 4];
    const char* pName;
    unsigned long long nNameSize;
    char padB[0x60 - 0x38 - 0x10];
    int nValue;
    unsigned short nFlags;
};

// 0x00000001413488A0
Info_1413488A0* sub_00000001413488A0(const Object_1413488A0* pObject, Info_1413488A0* pInfo)
{
    pInfo->nId = pObject->nId;
    sub_000000014005CDA0((String_140035890*)pInfo->aName, (const char*)pObject->pName, pObject->nNameSize);
    pInfo->nValue = pObject->nValue;
    pInfo->nFlags = pObject->nFlags;
    return pInfo;
}
