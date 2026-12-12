// Returns a copy of the object's stored name.

struct String
{
    unsigned char a[32];
};

void sub_000000014005CDA0(void* pObject, const void* pData, unsigned long long nSize);   // 0x000000014005CDA0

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
    sub_000000014005CDA0(&name, pName, nNameLength);
    return name;
}
