struct sub_140489BF0_String
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    sub_140489BF0_String()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

// A string followed by four words, cleared before the string is set up.
struct sub_140489BF0_Text
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char szBuffer[16];                      // 0x18
    unsigned long long aUnk28[4];           // 0x28

    sub_140489BF0_Text() : aUnk28()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct sub_140489BF0_Object
{
    sub_140489BF0_String tName;
    void* pUnk28;
    sub_140489BF0_Text tText;               // 0x30

    sub_140489BF0_Object();
};

// 0x0000000140489BF0
sub_140489BF0_Object::sub_140489BF0_Object()
{
}
