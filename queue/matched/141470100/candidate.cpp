struct sub_0000000141470100_Seconds
{
    long long nCount;
    long long count() const { return nCount; }
};

struct sub_0000000141470100_Microseconds
{
    sub_0000000141470100_Microseconds(const long long& nValue) : nCount(nValue) {}
    long long nCount;
};

inline sub_0000000141470100_Microseconds ToMicroseconds(const sub_0000000141470100_Seconds& tSeconds)
{
    return sub_0000000141470100_Microseconds(tSeconds.count() * 1000000);
}

struct sub_0000000141470100_Object
{
    char unk0x00[0xB0];                         // +0x00
    sub_0000000141470100_Seconds tSeconds;      // +0xB0
    bool bSet;                                  // +0xB8

    sub_0000000141470100_Microseconds GetDuration() const;
};

// 0x0000000141470100
sub_0000000141470100_Microseconds sub_0000000141470100_Object::GetDuration() const
{
    sub_0000000141470100_Seconds tResult = bSet ? tSeconds : sub_0000000141470100_Seconds{ 0 };
    return ToMicroseconds(tResult);
}
