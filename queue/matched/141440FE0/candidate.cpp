class String_0000000141440FE0
{
public:
    String_0000000141440FE0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_0000000141440FE0* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};
extern const char g_00000001415F6C40[];   // 0x00000001415F6C40

class Object_0000000141440FE0
{
public:
    String_0000000141440FE0 GetName() const;
};

// 0x0000000141440FE0
String_0000000141440FE0 Object_0000000141440FE0::GetName() const
{
    return String_0000000141440FE0(g_00000001415F6C40, 0);
}
