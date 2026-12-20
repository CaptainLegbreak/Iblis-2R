// An address's host: its name when it has one; otherwise its formatted form (0x1413463A0) up to the first ':'.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_140035890(const char* pText, unsigned long long nLength);   // 0x000000014005CDA0
    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }

    unsigned long long Find(const char* pNeedle, unsigned long long nCount) const
    {
        for (unsigned long long i = 0; i + nCount <= nSize; ++i)
        {
            unsigned long long j = 0;
            while (j < nCount && pData[i + j] == pNeedle[j])
                ++j;
            if (j == nCount)
                return i;
        }
        return (unsigned long long)-1;
    }

    unsigned long long Find(const char& c) const
    {
        return Find(&c, 1);
    }
};

struct Address_13463A0
{
    unsigned int type;                  // 0x00
    unsigned int pad4;
    const char* name;                   // 0x08
    unsigned long long length;          // 0x10
    char pad18[0x18];
    unsigned int ipv4;                  // 0x30
    unsigned short port;                // 0x34

    String_140035890 ToString() const;   // 0x00000001413463A0
    String_140035890 GetHost() const;
};

// 0x00000001413464A0
String_140035890 Address_13463A0::GetHost() const
{
    if (length != 0)
        return String_140035890(name, length);
    String_140035890 tFull = ToString();
    unsigned long long nEnd = tFull.Find(':');
    return String_140035890(tFull.pData, nEnd < tFull.nSize ? nEnd : tFull.nSize);
}
