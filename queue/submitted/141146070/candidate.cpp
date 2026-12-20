// Builds a path from pBase and the string 0x141166AF0 returns (0x141134310), then hands the path's text with the
// two arguments to 0x141133600 and returns its result.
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

    ~String_140035890()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};

struct Base_141146070;
String_140035890 sub_0000000141166AF0();   // 0x0000000141166AF0
String_140035890 sub_0000000141134310(Base_141146070* pBase, const String_140035890& sName);   // 0x0000000141134310
bool sub_0000000141133600(const char* szPath, void* p2, void* p3);   // 0x0000000141133600

inline String_140035890 MakePath_141146070(Base_141146070* pBase)
{
    String_140035890 sName = sub_0000000141166AF0();
    return sub_0000000141134310(pBase, sName);
}

// 0x0000000141146070
bool sub_0000000141146070(Base_141146070* pBase, void* p2, void* p3)
{
    bool bResult = sub_0000000141133600(MakePath_141146070(pBase).pData, p2, p3);
    return bResult;
}
