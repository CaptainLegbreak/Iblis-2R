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
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct Text_14016E150 : String_1400357E0
{
    Text_14016E150(const char* pText, unsigned long long nLength) { sub_000000014005CDB0(this, pText, nLength); }
    ~Text_14016E150()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* p = pData;
            sub_0000000140B3AC60()->Free(p);
        }
    }
};

inline int Compare_14016E150(const char* pA, unsigned long long nA, const char* pB, unsigned long long nB)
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

inline unsigned long long Length_14016E150(const char* szText)
{
    return *szText ? strlen(szText) : 0;
}
bool sub_000000014016DFA0();   // 0x000000014016DFA0
const char* sub_0000000140B89120();   // 0x0000000140B89120

// -1 when the check 0x14016DFA0 fails, else 0 when the setting 0x140B89120 is "true" and 1 when it isn't.
inline int State_14016E150()
{
    if (!sub_000000014016DFA0())
        return (int)-1ll;
    Text_14016E150 tTrue("true", 4);
    const char* szValue = sub_0000000140B89120();
    const unsigned int bDifferent = Compare_14016E150(tTrue.pData, tTrue.nSize, szValue, Length_14016E150(szValue)) != 0;
    return bDifferent;
}
struct Object_14016E150
{
    char unk0x00[0x0C];
    int nState;                     // 0x0C
};
// Keeps that state in the object.
// 0x000000014016E150
void sub_000000014016E150(Object_14016E150* pObject)
{
    pObject->nState = State_14016E150();
}
