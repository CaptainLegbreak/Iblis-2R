struct sub_1404D6310_String
{
    char* pData;
    unsigned long long nSize;
    unsigned long long nCapacity;
    char szBuffer[16];

    sub_1404D6310_String()
    {
        pData = szBuffer;
        nSize = 0;
        nCapacity = 0x800000000000000fULL;
        pData[0] = 0;
    }
};

struct sub_1404D6310_Object
{
    sub_1404D6310_String tName;
    void* pUnk28;
    void* pUnk30;
    void* pUnk38;

    sub_1404D6310_Object();
};

// 0x00000001404D6310
sub_1404D6310_Object::sub_1404D6310_Object()
    : pUnk28(nullptr), pUnk30(nullptr), pUnk38(nullptr)
{
}
