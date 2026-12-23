// Returns a copy of the object's stored name.

struct String
{
    unsigned char a[32];
};

struct String_140035890;
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Object
{
    unsigned char pad0[0xF8];
    const char* pName;
    unsigned long long nNameLength;
    String GetName() const;
};

// 0x0000000140C30730
String Object::GetName() const
{
    String name;
    sub_000000014005CDA0((String_140035890*)&name, (const char*)pName, nNameLength);
    return name;
}
