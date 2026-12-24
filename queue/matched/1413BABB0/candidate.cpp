// Returns the algorithm's name as a string.
class String_00000001413BABB0
{
public:
    String_00000001413BABB0(const char* szText, unsigned long long nLength)
        : nSize(0), nCapacity(15)
    {
        aBuffer[0] = 0;
        Assign(szText, nLength);
    }
    String_00000001413BABB0* Assign(const char* szText, unsigned long long nLength);   // 0x0000000140752A90

    char aBuffer[16];
    unsigned long long nSize;
    unsigned long long nCapacity;
};

class Object_00000001413BABB0
{
public:
    String_00000001413BABB0 GetName() const;
};

// 0x00000001413BABB0
String_00000001413BABB0 Object_00000001413BABB0::GetName() const
{
    return String_00000001413BABB0("ECDSA", 5);
}
