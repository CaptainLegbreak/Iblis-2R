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
    char* pData;                                     // 0x00
    unsigned long long nSize;                        // 0x08
    unsigned long long nCapacity;                    // 0x10
    char aBuffer[16];                                // 0x18

    String_1400357E0()
    {
        nSize = 0;
        pData = aBuffer;
        aBuffer[0] = 0;
        nCapacity = 0x800000000000000Full;
    }
    ~String_1400357E0()
    {
        if (!(nCapacity & 0x8000000000000000))
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
};

void sub_0000000140BD57E0(void* p, const char* szFormat, ...);   // 0x0000000140BD57E0
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Global_14153C970 { void* pHead; };
extern Global_14153C970 g_0000000141D68708;   // 0x0000000141D68708

// The known error codes and their texts, as an ordered map; its end node is the global itself.
struct Node_140BEE180
{
    Node_140BEE180* pParent;        // 0x00
    Node_140BEE180* pLeft;          // 0x08
    Node_140BEE180* pRight;         // 0x10
    unsigned long long nColor;      // 0x18
    unsigned int nCode;             // 0x20
    const char* szText;             // 0x28
};

inline Node_140BEE180* End_140BEE180() { return (Node_140BEE180*)&g_0000000141D68708; }

inline Node_140BEE180* Find_140BEE180(const unsigned int& nCode)
{
    Node_140BEE180* pFound = End_140BEE180();
    Node_140BEE180* pNode = pFound->pParent;
    while (pNode)
    {
        if (!(pNode->nCode < nCode))
        {
            pFound = pNode;
            pNode = pNode->pLeft;
        }
        else
            pNode = pNode->pRight;
    }
    if (pFound != End_140BEE180() && !(nCode < pFound->nCode))
        return pFound;
    return End_140BEE180();
}

struct Name_140BEE180
{
    const char* szName;             // 0x00
};

// Logs a failed channel request: its message formatted with the two names, then the text known for the error code
// (3000 to 3034 share one) and the code. Nothing is logged for code 0.
// 0x0000000140BEE180
void sub_0000000140BEE180(void* pUnused, const char* szFormat, const Name_140BEE180& tFirst, const Name_140BEE180& tSecond, const unsigned int& nError)
{
    unsigned int nCode = nError;
    if (!nCode)
        return;
    if (nCode >= 3000 && nCode <= 3034)
        nCode = 3000;
    String_1400357E0 tMessage;
    sub_0000000140BD57E0(&tMessage, szFormat, tFirst.szName, tSecond.szName);
    Node_140BEE180* pEntry = Find_140BEE180(nCode);
    if (pEntry != End_140BEE180())
        sub_0000000140B57020("BGSChannelService", 4, "<>", 0, "%s %s[Code: %d]", tMessage.pData, pEntry->szText, nError);
    else
        sub_0000000140B57020("BGSChannelService", 4, "<>", 0, "%s due to uncategorized error %d.", tMessage.pData, nError);
}
