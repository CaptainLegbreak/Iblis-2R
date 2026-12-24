// Builds a path from pBase and the string 0x1410E2640 returns (0x1410AFCD0), then hands the path's text with the
// two arguments to 0x1410AEFC0 and returns its result.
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
bool sub_00000001410AEFC0(const char* szPath, void* p2, void* p3);   // 0x00000001410AEFC0

inline String_1400357E0 MakePath_1410C1A30(Base_1410C1A30* pBase)
{
    String_1400357E0 sName = sub_00000001410E2640();
    return sub_00000001410AFCD0(pBase, sName);
}

// 0x00000001410C1A30
bool sub_00000001410C1A30(Base_1410C1A30* pBase, void* p2, void* p3)
{
    bool bResult = sub_00000001410AEFC0(MakePath_1410C1A30(pBase).pData, p2, p3);
    return bResult;
}
