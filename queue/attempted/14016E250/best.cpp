extern "C" unsigned long long __cdecl strlen(const char* szText);
#pragma intrinsic(strlen)
extern "C" int __cdecl memcmp(const void* pA, const void* pB, unsigned long long nSize);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60

struct String_1400357E0
{
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Text_14016E420 : String_1400357E0
{
    Text_14016E420(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    explicit Text_14016E420(const char* pText);
    ~Text_14016E420()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

inline int Compare_14016E420(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
{
    unsigned long long n = nB >= nA ? nA : nB;
    if (n != 0)
    {
        int nResult = memcmp(pA, pB, n);
        if (nResult != 0)
            return nResult;
    }
    return (int)(nA - nB);
}

inline unsigned long long Length_14016E420(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}
inline Text_14016E420::Text_14016E420(const char* pText) : Text_14016E420(pText, Length_14016E420(pText)) {}

inline int CompareTo_14016E250(const String_1400357E0& tText, const char* szValue)
{
    return Compare_14016E420(tText.pData, tText.nSize, szValue, Length_14016E420(szValue));
}

bool sub_000000014016DFA0();   // 0x000000014016DFA0
const char* sub_0000000140B89120();   // 0x0000000140B89120

struct Table_140B89090;
Table_140B89090* sub_0000000140B89090();   // 0x0000000140B89090
struct Map_140B89240;
struct String_140C2E2D0;
struct String_140B89240;
String_140B89240* sub_0000000140B89240(Map_140B89240* pMap, const String_140C2E2D0* pKey);   // 0x0000000140B89240
struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0

struct Settings_14016E250
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Set(int nScope, const char* szKey, const char* szValue);   // 0x20
};

// Stores the "ShareGameDataOptIn" setting as "true" (bOptOut false) or "false", when the stored value is valid and differs.
extern const char g_0000000141633418[19];   // 0x0000000141633418

// 0x000000014016E250
void sub_000000014016E250(bool bOptOut)
{
    if (!sub_000000014016DFA0())
        return;

    const char* szValue = bOptOut ? "false" : "true";
    const char* szCurrent = sub_0000000140B89120();
    if (!CompareTo_14016E250(Text_14016E420(szValue), szCurrent))
        return;

    {
        Table_140B89090* pTable = sub_0000000140B89090();
        Text_14016E420 tKey(g_0000000141633418, *g_0000000141633418 ? sizeof(g_0000000141633418) - 1 : 0);
        String_140B89240* pEntry = sub_0000000140B89240((Map_140B89240*)pTable, (const String_140C2E2D0*)&tKey);
        ((String_1400357E0*)pEntry)->assign(szValue, Length_14016E420(szValue));
    }
    ((Settings_14016E250*)((char*)sub_0000000140B8B7B0() + 0x5087B8))->Set(0, "ShareGameDataOptIn", szValue);
}
