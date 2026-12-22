typedef struct _RTL_SRWLOCK { void* Ptr; } SRWLOCK;
extern "C" __declspec(dllimport) void __stdcall AcquireSRWLockExclusive(SRWLOCK* pLock);
extern "C" __declspec(dllimport) void __stdcall ReleaseSRWLockExclusive(SRWLOCK* pLock);

struct IAllocator_415AEB00;
struct IAllocatorVtbl_85FD60
{
    void* pSlots[4];
    void (*Free)(IAllocator_415AEB00* pThis, void* pMemory);
};
struct IAllocator_415AEB00
{
    IAllocatorVtbl_85FD60* pVtbl;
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
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pMemory = pData;
            IAllocator_415AEB00* pAllocator = sub_0000000140BB4BD0();
            pAllocator->pVtbl->Free(pAllocator, pMemory);
        }
    }
};

struct Node_0000000141500AE0;
struct Tree_0000000141500A70
{
    Node_0000000141500AE0* pRoot;
};
void sub_0000000141500A70(Tree_0000000141500A70* pTree);   // 0x0000000141500A70

// The flow-control rules: a tree and its bookkeeping (0x28 bytes).
struct Entry_1415017A0
{
    Tree_0000000141500A70 tTree;            // 0x00
    void* aData[4];                         // 0x08

    ~Entry_1415017A0() { sub_0000000141500A70(&tTree); }
};

struct Table_1415017A0
{
    void operator=(Entry_1415017A0* pEntry);   // 0x0000000141500B50
};

struct Parsed_141501680
{
    bool bOk;                               // 0x00
    Entry_1415017A0 tRules;                 // 0x08
};

struct Json_141501680;
Parsed_141501680* sub_0000000141510240(Parsed_141501680* pResult, const Json_141501680* pJson, int nVersion);   // 0x0000000141510240
String_140035890* sub_000000014150F3F0(String_140035890* pResult, const Json_141501680* pJson);   // 0x000000014150F3F0
int sub_00000001414DDBA0();   // 0x00000001414DDBA0
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10

struct FlowControl_141501680
{
    char pad00[0x58];
    int nVersion;                           // 0x58
    char pad5C[4];
    Table_1415017A0 tTable;                 // 0x60
    char pad61[0x27];
    SRWLOCK tLock;                          // 0x88

    bool sub_0000000141501680(const Json_141501680* pJson);
};

// Parses new flow-control rules and swaps them in under the lock; logs the rules text when they fail to parse.
// 0x0000000141501680
bool FlowControl_141501680::sub_0000000141501680(const Json_141501680* pJson)
{
    Parsed_141501680 tParsed;
    sub_0000000141510240(&tParsed, pJson, nVersion);
    bool bResult;
    if (tParsed.bOk)
    {
        AcquireSRWLockExclusive(&tLock);
        tTable.operator=(&tParsed.tRules);
        ReleaseSRWLockExclusive(&tLock);
        if (sub_00000001414DDBA0())
            sub_00000001414DDBA0();
        bResult = true;
    }
    else
    {
        if (sub_00000001414DDBA0() && sub_00000001414DDBA0() <= 4)
        {
            String_140035890 tText;
            sub_0000000140BD1C10("Telemetry", 4, "<>", 0, "FlowControl: Failed to parse rules: '%s'", sub_000000014150F3F0(&tText, pJson)->pData);
        }
        bResult = false;
    }
    return bResult;
}
