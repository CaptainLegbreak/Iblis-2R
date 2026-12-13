struct sub_0000000140C1BC50_Object
{
    char unk0x00[0x30];             // +0x00
    char* pData;                    // +0x30
    unsigned long long nSize;       // +0x38
    unsigned long long nCapacity;   // +0x40
    char aBuffer[0x90];             // +0x48
    bool bD8;                       // +0xD8
    char unk0xD9[0x0F];             // +0xD9
    bool bE8;                       // +0xE8

    sub_0000000140C1BC50_Object();
};

// 0x0000000140C1BC50
sub_0000000140C1BC50_Object::sub_0000000140C1BC50_Object()
{
    nSize = 0;
    pData = aBuffer;
    pData[0] = 0;
    nCapacity = 0x8000000000000031;
    bD8 = false;
    bE8 = false;
}
