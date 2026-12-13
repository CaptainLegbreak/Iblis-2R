struct sub_00000001414FE740_Seconds
{
    long long nCount;
    long long count() const { return nCount; }
};

struct sub_00000001414FE740_Microseconds
{
    sub_00000001414FE740_Microseconds(const long long& nValue) : nCount(nValue) {}
    long long nCount;
};

inline sub_00000001414FE740_Microseconds ToMicroseconds(const sub_00000001414FE740_Seconds& tSeconds)
{
    return sub_00000001414FE740_Microseconds(tSeconds.count() * 1000000);
}

struct sub_00000001414FE740_Object
{
    char unk0x00[0xB0];                         // +0x00
    sub_00000001414FE740_Seconds tSeconds;      // +0xB0
    bool bSet;                                  // +0xB8

    sub_00000001414FE740_Microseconds GetDuration() const;
};

// 0x00000001414FE740
sub_00000001414FE740_Microseconds sub_00000001414FE740_Object::GetDuration() const
{
    sub_00000001414FE740_Seconds tResult = bSet ? tSeconds : sub_00000001414FE740_Seconds{ 0 };
    return ToMicroseconds(tResult);
}
