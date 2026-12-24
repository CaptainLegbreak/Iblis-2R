struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0;
struct Param2_1400648B0 { unsigned long long value; };
// non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
__declspec(noalias) String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nLength);   // 0x00000001400648B0

// A string with a 16-character buffer of its own; the capacity's top bit marks that the buffer is in use.
struct String_140BC5C20
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bLocal : 1;
    char aBuffer[16];                       // 0x18

    ~String_140BC5C20()
    {
        if (!bLocal)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    String_140BC5C20& operator=(const String_140BC5C20& tOther)
    {
        sub_00000001400648B0((String_1400357E0*)this, tOther.pData, { tOther.nSize });
        return *this;
    }
};
// One friend that the client knows of.
struct Friend_140BC5C20
{
    String_140BC5C20 tTag;                  // 0x00
    String_140BC5C20 tName;                 // 0x28
    int nStatus;                            // 0x50
    unsigned long long nAccount;            // 0x58
    unsigned long long nTime;               // 0x60
};
struct Friends_140BC5C20
{
    Friend_140BC5C20* pData;                // 0x00
    unsigned long long nCount;              // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Friends_140BC5C20() : pData(nullptr), nCount(0), nCapacity(0), bNotOwned(0) {}
    ~Friends_140BC5C20()
    {
        for (Friend_140BC5C20 *p = pData, *pEnd = pData + nCount; p != pEnd; ++p)
            p->~Friend_140BC5C20();
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};
struct List_140BC5C20
{
    // non-original: stands for what the original build knew about this function: it leaves the memory of its callers alone.
    __declspec(noalias) void sub_0000000140BD9F50(Friends_140BC5C20* pFriends);   // 0x0000000140BD9F50
};
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
struct Text_140BC5C20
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
// 0x0000000140BC5C20
bool sub_0000000140BC5C20(const Text_140BC5C20* pName, Friend_140BC5C20* pFriend)
{
    bool bFound = false;
    Friends_140BC5C20 tFriends;
    ((List_140BC5C20*)((char*)sub_0000000140B8B7B0() + 0x508980))->sub_0000000140BD9F50(&tFriends);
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
