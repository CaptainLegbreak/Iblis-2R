extern "C" unsigned char __cdecl _rotl8(unsigned char nValue, unsigned char nShift);
extern "C" unsigned char __cdecl _rotr8(unsigned char nValue, unsigned char nShift);
extern "C" unsigned char __cdecl _addcarry_u8(unsigned char nCarry, unsigned char nA, unsigned char nB, unsigned char* pOut);
extern "C" unsigned char __cdecl _subborrow_u8(unsigned char nBorrow, unsigned char nA, unsigned char nB, unsigned char* pOut);
#pragma intrinsic(_rotl8, _rotr8, _addcarry_u8, _subborrow_u8)

extern "C" void _ReadWriteBarrier();
#pragma intrinsic(_ReadWriteBarrier)
extern "C" void __nop();
#pragma intrinsic(__nop)
namespace
{
// 0x0000000140078480
__declspec(noinline) void sub_0000000140078480(unsigned char* pByte)
{
    unsigned char n = _rotr8(*pByte, 3);
    n ^= 0xD0;
    n -= 0x45;
    *pByte = _rotr8(n, 2);
}
// 0x0000000140078490
__declspec(noinline) void sub_0000000140078490(unsigned char* pByte)
{
    unsigned char n = _rotl8(*pByte, 2);
    n += 0x45;
    n ^= 0xD0;
    *pByte = _rotl8(n, 3);
}
}

struct ModuleRange_0000000140251160
{
    unsigned long long nBase;               // 0x00
    unsigned long long nSize;               // 0x08
};
extern ModuleRange_0000000140251160* g_0000000141D68230;   // 0x0000000141D68230

struct Guard_0000000140251160
{
    char pad00[0x11];
    unsigned char nExpected;                // 0x11
};
extern Guard_0000000140251160* g_0000000141D68208;   // 0x0000000141D68208
extern const unsigned char g_0000000141717CC8[16];   // 0x0000000141717CC8
extern const unsigned char g_0000000141717CE8[16];   // 0x0000000141717CE8

__forceinline unsigned char Turn_140089B40(unsigned char n)
{
    return _rotl8((unsigned char)(_rotr8(n, 3) ^ 0xC7), 3);
}
__forceinline unsigned char Map_140089B40(const unsigned char* pTable, unsigned long long n)
{
    return (unsigned char)((pTable[n >> 4] << 4) | pTable[n & 0xF]);
}

// Reads address 0 when the callback is not one the module can call.
__forceinline void CheckCallback_140089B40(const void* pfnCallback)
{
    unsigned char nCheck;
    volatile unsigned char& nStore = nCheck;   // non-original: volatile, as each branch of the original stores its value
    if (!pfnCallback)
        nStore = 0xEE;
    else
    {
        ModuleRange_0000000140251160* pRange = g_0000000141D68230;
        if (!pRange)
            nStore = 0xEF;
        else
        {
            const unsigned long long nAddress = (unsigned long long)pfnCallback;
            const unsigned char nCode = nAddress < pRange->nBase + pRange->nSize && nAddress >= pRange->nBase ? 0x69 : 0x68;
            nStore = Map_140089B40(g_0000000141717CC8, (unsigned long long)Turn_140089B40(nCode) ^ 0xCE);
        }
    }
    _ReadWriteBarrier();
    sub_0000000140078480(&nCheck);
    // non-original: the barrier keeps the add and the subtract apart; link-time code generation didn't fold them either
    unsigned char n = nCheck;
    n += 4;
    _ReadWriteBarrier();
    n -= 4;
    nCheck = n;
    sub_0000000140078490(&nCheck);
    const unsigned char nResult = nCheck;
    if (Turn_140089B40((unsigned char)(Map_140089B40(g_0000000141717CE8, nResult) ^ 0xCE)) == g_0000000141D68208->nExpected)
    {
        const volatile unsigned char* pNull = nullptr;
        int nCrash = *pNull;
    }
}

typedef bool (*Callback_140089B40)();
struct Entry_14008AA90
{
    unsigned int nId;                       // 0x00
    Callback_140089B40 pfnCallback;         // 0x08
};
struct Gap_14008AA90
{
    Entry_14008AA90* pFirst;                // 0x00
    Entry_14008AA90* pAssign;               // 0x08
    Entry_14008AA90* pLast;                 // 0x10
};
struct Vector_14008AA90
{
    Entry_14008AA90* pData;                 // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity : 63;      // 0x10
    unsigned long long bNotOwned : 1;

    Gap_14008AA90 InsertGap(Entry_14008AA90* pPosition);   // 0x000000014008AA90
    void Insert(Entry_14008AA90* pPosition, const Entry_14008AA90& tEntry)
    {
        const Gap_14008AA90 tGap = InsertGap(pPosition);
        if (tGap.pFirst == tGap.pAssign)
            *tGap.pAssign = tEntry;
        else
            *tGap.pFirst = tEntry;
    }
};
struct Map_1400893F0
{
    char unk0x00[0x28];
    Vector_14008AA90 tCallbacks;            // 0x28
};
Map_1400893F0* sub_00000001400891E0();   // 0x00000001400891E0

__forceinline Entry_14008AA90* Search_140089B40(Entry_14008AA90* p, Entry_14008AA90* pLast, const Entry_14008AA90& tEntry)
{
    for (; p != pLast; ++p)
    {
        if (p->nId == tEntry.nId && p->pfnCallback == tEntry.pfnCallback)
            break;
    }
    if (p != pLast)
        _ReadWriteBarrier();   // non-original: keeps the search, whose result is not used
    return p;
}
__forceinline Entry_14008AA90* LowerBound_140089B40(Entry_14008AA90* pFirst, Entry_14008AA90* pLast, const Entry_14008AA90& tEntry)
{
    while (pFirst != pLast)
    {
        Entry_14008AA90* pMiddle = pFirst + (pLast - pFirst) / 2;
        if (pMiddle->nId < tEntry.nId)
            pFirst = pMiddle + 1;
        else
            pLast = pMiddle;
    }
    return pFirst;
}

// Adds a callback to the list, which is kept in the order of the ids.
// 0x0000000140089B40
void sub_0000000140089B40(int nId, bool (*pfnCallback)())
{
    CheckCallback_140089B40((const void*)pfnCallback);
    Entry_14008AA90 tEntry;
    tEntry.pfnCallback = pfnCallback;
    tEntry.nId = nId;
    Vector_14008AA90& tList = sub_00000001400891E0()->tCallbacks;
    Entry_14008AA90* pFirst = tList.pData;
    Entry_14008AA90* pLast = tList.pData + tList.nSize;
    Search_140089B40(pFirst, pLast, tEntry);
    tList.Insert(LowerBound_140089B40(pFirst, pLast, tEntry), tEntry);
}
