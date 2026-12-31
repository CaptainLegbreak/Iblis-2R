// Builds the same path as 1410C1A30, reads the file at that path into a string (0x1410AF0E0) and writes the
// text to the stream; returns whether the read worked.
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_1400357E0() : pData(nullptr), nSize(0), nCapacity(0) {}

    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

struct Base_1410C1A30;
String_1400357E0 sub_00000001410E2640();   // 0x00000001410E2640
String_1400357E0 sub_00000001410AFCD0(Base_1410C1A30* pBase, const String_1400357E0& sName);   // 0x00000001410AFCD0
// non-original: noalias, link-time code generation knew that this function doesn't keep the address of the string it fills.
__declspec(noalias) bool sub_00000001410AF0E0(const char* szPath, String_1400357E0* pText);   // 0x00000001410AF0E0
struct sub_00000001402DD770_Stream;
sub_00000001402DD770_Stream* sub_00000001402DD770(sub_00000001402DD770_Stream* pThis, const char* pData, long long nCount);   // 0x00000001402DD770

inline String_1400357E0 MakePath_1410C1AF0(Base_1410C1A30* pBase)
{
    String_1400357E0 sName = sub_00000001410E2640();
    return sub_00000001410AFCD0(pBase, sName);
}
inline bool ReadText_1410C1AF0(const char* szPath, sub_00000001402DD770_Stream* pOut)
{
    String_1400357E0 sText;
    if (!sub_00000001410AF0E0(szPath, &sText))
        return false;
    sub_00000001402DD770(pOut, sText.pData, sText.nSize);
    return true;
}

// 0x00000001410C1AF0
bool sub_00000001410C1AF0(Base_1410C1A30* pBase, sub_00000001402DD770_Stream* pOut)
{
    const String_1400357E0& sPath = MakePath_1410C1AF0(pBase);
    return ReadText_1410C1AF0(sPath.pData, pOut);
}
