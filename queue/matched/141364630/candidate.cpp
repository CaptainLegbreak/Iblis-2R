struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct String_141364630
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10   top bit: inline storage
    char aBuffer[16];                       // 0x18
};

struct Name_141364630
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

struct Object_141364630
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual bool HasName();
    char pad008[0x358];
    Name_141364630* pName;                  // 0x360
};

// Copies the object's name into pOut, or makes pOut an empty string when it has none.
// 0x0000000141364630
String_141364630* sub_0000000141364630(Object_141364630* pObject, String_141364630* pOut)
{
    if (!pObject->HasName())
    {
        pOut->nSize = 0;
        pOut->pData = pOut->aBuffer;
        pOut->nCapacity = 0x800000000000000f;
        pOut->pData[0] = 0;
        return pOut;
    }
    sub_000000014005CDA0(reinterpret_cast<String_140035890*>(pOut), pObject->pName->pData, pObject->pName->nSize);
    return pOut;
}
