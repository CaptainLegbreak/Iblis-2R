// Constructs a record holding two empty short strings followed by four cleared pointers.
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

struct sub_1404D6340_Object
{
    sub_1404D6310_String tFirst;    // 0x00
    void* pUnk28;                   // 0x28
    sub_1404D6310_String tSecond;   // 0x30
    void* aUnk58[4];                // 0x58

    sub_1404D6340_Object();
};

// 0x00000001404D6340
sub_1404D6340_Object::sub_1404D6340_Object()
    : aUnk58()
{
}
