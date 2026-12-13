// Returns the algorithm's name as a string.
class String_0000000141455160
{
public:
    String_0000000141455160(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_0000000141455160* Assign(const char* szText, unsigned long long nLength);   // 0x00000001407C3660

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

class Object_0000000141455160
{
public:
    String_0000000141455160 GetName() const;
};

// 0x0000000141455160
String_0000000141455160 Object_0000000141455160::GetName() const
{
    return String_0000000141455160("RSA", 3);
}
