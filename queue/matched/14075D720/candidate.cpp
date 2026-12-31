// iblis: std:c++17
#include <new>
extern "C" int __cdecl memcmp(const void* pLeft, const void* pRight, unsigned long long nSize);
extern "C" void* __cdecl memset(void* p, int c, unsigned long long n);
#pragma intrinsic(memset)
extern "C" unsigned long long __cdecl strlen(const char* sz);
#pragma intrinsic(strlen)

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
};
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

inline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }

struct String_000000014005D040
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[16];                       // 0x18

    String_000000014005D040(const char* sz) { sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), sz, Length(sz)); }
    ~String_000000014005D040()
    {
        if (!bNotOwned)
        {
            void* pMemory = pData;
            sub_0000000140B3AC60()->Free(pMemory);
        }
    }
    void Assign(const char* sz) { reinterpret_cast<String_1400357E0*>(this)->assign(sz, Length(sz)); }
    __forceinline int Compare(const char* p, unsigned long long nOther) const
    {
        unsigned long long n = nOther < nSize ? nOther : nSize;
        if (n)
        {
            const int nOrder = memcmp(pData, p, n);
            if (nOrder)
                return nOrder;
        }
        return (int)nSize - (int)nOther;
    }
    bool operator==(const String_000000014005D040& t) const
    {
        return Compare(t.pData, t.nSize) == 0;
    }
};

struct CVar_14075D720
{
    String_000000014005D040 tName;          // 0x00
    String_000000014005D040 tDefault;       // 0x28
    String_000000014005D040 tHelp;          // 0x50
    unsigned int nFlags;                    // 0x78
    int nRevision;                          // 0x7C
    float fMin;                             // 0x80
    float fMax;                             // 0x84
    String_000000014005D040 tValue;         // 0x88
    float fValue;                           // 0xB0
    int nValue;                             // 0xB4
};

typedef void* Entry_14075E060;
struct Array_1404AF730;
void* sub_00000001404AF730(Array_1404AF730* pArray, unsigned long long nRequired);   // 0x00000001404AF730
struct Gap_14075E060
{
    Entry_14075E060* pFirst;                // 0x00
    Entry_14075E060* pAssign;               // 0x08
    Entry_14075E060* pLast;                 // 0x10
};
struct Vector_14075E060
{
    Entry_14075E060* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_14075E060 InsertGap(Entry_14075E060* pPosition);   // 0x000000014075E060
    void Insert(Entry_14075E060* pPosition, const Entry_14075E060& tValue)
    {
        const Gap_14075E060 tGap = InsertGap(pPosition);
        if (tGap.pFirst == tGap.pAssign)
            new (tGap.pAssign) Entry_14075E060(tValue);
        else
            *tGap.pFirst = tValue;
    }
    void Reserve(unsigned long long nRequired)
    {
        if (nRequired > nCapacity)
        {
            Entry_14075E060* const pNew = (Entry_14075E060*)sub_00000001404AF730(reinterpret_cast<Array_1404AF730*>(this), nRequired);
            Entry_14075E060* pTo = pNew;
            for (Entry_14075E060 *p = pData, *pEnd = pData + nSize; p != pEnd; ++pTo, ++p)
                new (pTo) Entry_14075E060(*p);
            if (!bNotOwned)
            {
                void* pMemory = pData;
                sub_0000000140B3AC60()->Free(pMemory);
                pData = nullptr;
            }
            pData = pNew;
            bNotOwned = 0;
        }
    }
    void PushBack(const Entry_14075E060& tValue)
    {
        const long long nIndex = &tValue - pData;
        if (nSize == nCapacity)
            Reserve(nCapacity + 1);
        if ((unsigned long long)nIndex < nSize)
            new (pData + nSize) Entry_14075E060(pData[nIndex]);
        else
            new (pData + nSize) Entry_14075E060(tValue);
        ++nSize;
    }
};
struct Value_14075DE30;
struct Map_14075DE30
{
    Value_14075DE30& operator[](String_000000014005D040&& tKey);   // 0x000000014075DE30
    char aUnk0x00[0x20];                    // 0x00
};
struct Owner_14075CAD0
{
    Map_14075DE30 tByName;                  // 0x00
    Vector_14075E060 tBuffer;               // 0x20
};
extern Owner_14075CAD0* g_0000000141E0B618;   // 0x0000000141E0B618

void sub_000000014075D3D0();   // 0x000000014075D3D0
void* sub_000000014075D5E0(const char* szName);   // 0x000000014075D5E0
int sub_00000001414E6E40(const char* szFirst, const char* szSecond);   // 0x00000001414E6E40
double sub_00000001414F5C50(const char* szText);   // 0x00000001414F5C50
// iblis: differs the C library's atof: takes the text and leaves its double in xmm0, which this caller converts and stores
int atoi(const char* szText);   // 0x00000001414E7C80
void sub_000000014075C880(CVar_14075D720* pCVar);   // 0x000000014075C880

// A callable kept inline or, where the low bit is set, on the heap.
struct Function_14075D720
{
    void* aSlot[5];                         // 0x00

    Function_14075D720()
    {
        memset(this, 0, sizeof(*this));
        *(unsigned long long*)aSlot = 1;
    }
    Function_14075D720(void** pVtbl, void* pCapture) { aSlot[1] = pCapture; aSlot[0] = pVtbl; }
};
extern void* g_0000000141668258[];   // 0x0000000141668258
struct Object_140079380;
void sub_0000000140079380(Object_140079380* pThis);   // 0x0000000140079380
// A command of the debug console.
struct CommandText_14075D720
{
    char aString[0x28];                     // 0x00

    CommandText_14075D720(const char* sz) { sub_000000014005CDB0(reinterpret_cast<String_1400357E0*>(this), sz, Length(sz)); }
};
struct Command_14075D720
{
    CommandText_14075D720 tName;            // 0x00
    CommandText_14075D720 tHelp;            // 0x28
    Function_14075D720 tRun;                // 0x50
    Function_14075D720 tComplete;           // 0x78

    Command_14075D720(CVar_14075D720* pCVar) : tName(pCVar->tName.pData), tHelp(pCVar->tHelp.pData), tRun(g_0000000141668258, pCVar) {}
    ~Command_14075D720() { sub_0000000140079380(reinterpret_cast<Object_140079380*>(this)); }
};

// Finds a cvar by its name, or makes it: files it by name and in the sorted list, sets it to its default and then to
// what the settings file says.
// 0x000000014075D720
CVar_14075D720* sub_000000014075D720(const char* szName, const char* szDefault, unsigned int nFlags, const char* szHelp, float fMin, float fMax)
{
    sub_000000014075D3D0();
    if (void* pFound = sub_000000014075D5E0(szName))
        return (CVar_14075D720*)pFound;
    CVar_14075D720* pCVar = reinterpret_cast<CVar_14075D720*>(&g_0000000141E0B618->tByName[String_000000014005D040(szName)]);
    bool bInserted = false;
    for (unsigned int i = 0; i < g_0000000141E0B618->tBuffer.nSize; ++i)
    {
        const char* const szOther = reinterpret_cast<CVar_14075D720*>(g_0000000141E0B618->tBuffer.pData[i])->tName.pData;
        if (sub_00000001414E6E40(szName, szOther) < 0)
        {
            g_0000000141E0B618->tBuffer.Insert(g_0000000141E0B618->tBuffer.pData + i, (Entry_14075E060&)pCVar);
            bInserted = true;
            break;
        }
    }
    if (!bInserted)
        g_0000000141E0B618->tBuffer.PushBack((Entry_14075E060&)pCVar);
    pCVar->tName.Assign(szName);
    pCVar->tHelp.Assign(szHelp);
    pCVar->tValue.Assign(szDefault);
    pCVar->tDefault.Assign(szDefault);
    pCVar->nFlags = nFlags;
    pCVar->fMin = fMin;
    pCVar->fMax = fMax;
    const float fValue = (float)sub_00000001414F5C50(pCVar->tValue.pData);
    const char* szValue = pCVar->tValue.pData;
    pCVar->fValue = fValue;
    pCVar->nValue = atoi(szValue);
    sub_000000014075C880(pCVar);
    Command_14075D720 tCommand(pCVar);
    if (pCVar->tDefault == pCVar->tValue)
        pCVar->nFlags &= ~0x10000;
    return pCVar;
}
