// Returns a copy of the object's stored name.

struct String
{
    unsigned char a[32];
};

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Object
{
    unsigned char pad0[0xF8];
    const char* pName;
    unsigned long long nNameLength;
    String GetName() const;
};

// 0x0000000140BB57D0
String Object::GetName() const
{
    String name;
    sub_000000014005CDB0((String_1400357E0*)&name, (const char*)pName, nNameLength);
    return name;
}
