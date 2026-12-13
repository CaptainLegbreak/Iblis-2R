// Returns the algorithm's name as a string.
class String_0000000141448EF0
{
public:
    String_0000000141448EF0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_0000000141448EF0* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

class Object_0000000141448EF0
{
public:
    String_0000000141448EF0 GetName() const;
};

// 0x0000000141448EF0
String_0000000141448EF0 Object_0000000141448EF0::GetName() const
{
    return String_0000000141448EF0("DH", 2);
}
