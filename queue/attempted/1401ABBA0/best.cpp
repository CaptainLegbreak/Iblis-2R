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
IAllocator_415AEB00* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0

struct String_140035890
{
    String_140035890& assign(const char* pText, unsigned long long nLength);   // 0x0000000140069E00
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

struct Text_1401ABD70 : String_140035890
{
    Text_1401ABD70(const char* pText, unsigned long long nLength) { sub_000000014005CDA0(this, pText, nLength); }
    explicit Text_1401ABD70(const char* pText);
    ~Text_1401ABD70()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140BB4BD0()->Free(p);
        }
    }
};

inline int Compare_1401ABD70(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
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

inline unsigned long long Length_1401ABD70(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}
inline Text_1401ABD70::Text_1401ABD70(const char* pText) : Text_1401ABD70(pText, Length_1401ABD70(pText)) {}

inline int CompareTo_1401ABBA0(const String_140035890& tText, const char* szValue)
{
    return Compare_1401ABD70(tText.pData, tText.nSize, szValue, Length_1401ABD70(szValue));
}

bool sub_00000001401AB8F0();   // 0x00000001401AB8F0
const char* sub_0000000140C03BA0();   // 0x0000000140C03BA0

struct Table_140C03B10;
Table_140C03B10* sub_0000000140C03B10();   // 0x0000000140C03B10
struct Map_140C03CC0;
struct String_140CA9E50;
struct String_140C03CC0;
String_140C03CC0* sub_0000000140C03CC0(Map_140C03CC0* pMap, const String_140CA9E50* pKey);   // 0x0000000140C03CC0
struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0

struct Settings_1401ABBA0
{
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Set(int nScope, const char* szKey, const char* szValue);   // 0x20
};

// Stores the "ShareGameDataOptIn" setting as "true" (bOptOut false) or "false", when the stored value is valid and differs.
extern const char g_000000014171F610[19];   // 0x000000014171F610

// 0x00000001401ABBA0
void sub_00000001401ABBA0(bool bOptOut)
{
    if (!sub_00000001401AB8F0())
        return;

    const char* szValue = bOptOut ? "false" : "true";
    const char* szCurrent = sub_0000000140C03BA0();
    if (!CompareTo_1401ABBA0(Text_1401ABD70(szValue), szCurrent))
        return;

    {
        Table_140C03B10* pTable = sub_0000000140C03B10();
        Text_1401ABD70 tKey(g_000000014171F610, *g_000000014171F610 ? sizeof(g_000000014171F610) - 1 : 0);
        String_140C03CC0* pEntry = sub_0000000140C03CC0((Map_140C03CC0*)pTable, (const String_140CA9E50*)&tKey);
        ((String_140035890*)pEntry)->assign(szValue, Length_1401ABD70(szValue));
    }
    ((Settings_1401ABBA0*)((char*)sub_0000000140C062C0() + 0x5087B8))->Set(0, "ShareGameDataOptIn", szValue);
}
