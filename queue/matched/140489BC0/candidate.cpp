struct sub_140489BC0_String
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    sub_140489BC0_String()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct sub_140489BC0_Object
{
    sub_140489BC0_String tName;
    void* pUnk28;
    void* pUnk30;
    void* pUnk38;

    sub_140489BC0_Object();
};

// 0x0000000140489BC0
sub_140489BC0_Object::sub_140489BC0_Object()
    : pUnk28(nullptr), pUnk30(nullptr), pUnk38(nullptr)
{
}
