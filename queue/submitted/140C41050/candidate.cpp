struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
struct String_140035890;
struct Param2_140069E00 { unsigned long long value; };
// non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
__declspec(noalias) String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nLength);   // 0x0000000140069E00

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140C41050
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    ~String_140C41050()
    {
        if (!bLocal)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
    String_140C41050& operator=(const String_140C41050& tOther)
    {
        sub_0000000140069E00((String_140035890*)this, tOther.pData, { tOther.nSize });
        return *this;
    }
};
// One friend that the client knows of.
struct Friend_140C41050
{
    String_140C41050 tTag;                  // 0x00
    String_140C41050 tName;                 // 0x28
    int nStatus;                            // 0x50
    unsigned long long nAccount;            // 0x58
    unsigned long long nTime;               // 0x60
};
struct Friends_140C41050
{
    Friend_140C41050* pData;                // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Friends_140C41050() : pData(nullptr), nCount(0), nCapacity(0), bNotOwned(0) {}
    ~Friends_140C41050()
    {
        for (Friend_140C41050 *p = pData, *pEnd = pData + nCount; p != pEnd; ++p)
            p->~Friend_140C41050();
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140BB4BD0()->Free(pMemory);
        }
    }
};
struct List_140C41050
{
    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
    __declspec(noalias) void sub_0000000140C55350(Friends_140C41050* pFriends);   // 0x0000000140C55350
};
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
struct Text_140C41050
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};

inline bool IsUpper(unsigned int c) { return c >= 'A' && c <= 'Z'; }
inline int Lower(int c) { return IsUpper(c) ? c + 0x20 : c; }

// Compares two texts without regard to the case of the letters A to Z.
inline int Compare(const char* sz1, const char* sz2)
{
    int n1, n2;
    do
    {
        n1 = (unsigned char)Lower(*sz1++);
        n2 = (unsigned char)Lower(*sz2++);
    } while (n1 && n1 == n2);
    return n1 - n2;
}

// Copies the friend whose name is the given text. Says whether there is one.
// 0x0000000140C41050
bool sub_0000000140C41050(const Text_140C41050* pName, Friend_140C41050* pFriend)
{
    bool bFound = false;
    Friends_140C41050 tFriends;
    ((List_140C41050*)((char*)sub_0000000140C062C0() + 0x5089B0))->sub_0000000140C55350(&tFriends);
    for (int i = 0; i < tFriends.nCount; ++i)
    {
        if (Compare(tFriends.pData[i].tName.pData, pName->pData) == 0)
        {
            bFound = true;
            *pFriend = tFriends.pData[i];
            break;
        }
    }
    return bFound;
}
