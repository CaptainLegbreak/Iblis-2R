// Replaces the callback held inline at +0x80 of an object with a new one that wraps pValue. A pointer outside the
// game module first goes through the protected module check.
extern "C" unsigned char __cdecl _rotl8(unsigned char nValue, unsigned char nShift);
extern "C" unsigned char __cdecl _rotr8(unsigned char nValue, unsigned char nShift);
#pragma intrinsic(_rotl8, _rotr8)

union Tagged14005F1C0
{
    unsigned char bHeap : 1;
    unsigned long long nValue;
};

struct Callable_140255AD0
{
    virtual void Destroy(bool bFree);
};

struct Module_140255AD0
{
    const unsigned char* pBase;      // 0x00
    unsigned long long nSize;        // 0x08
};

struct Guard_140255AD0
{
    unsigned char aPad[0x11];
    unsigned char nExpected;         // 0x11
};

struct Callback_140255AD0
{
    Tagged14005F1C0 tTarget;         // 0x00
    void* pValue;                    // 0x08
};

struct Object_140255AD0
{
    unsigned char aPad[0x80];
    Callback_140255AD0 tCallback;    // 0x80
};

void sub_000000014005F1C0(Tagged14005F1C0* pTagged);   // 0x000000014005F1C0
// 0x0000000140078480
static __declspec(noinline) void sub_0000000140078480(unsigned char* pByte)
{
    unsigned char n = _rotr8(*pByte, 3);
    n ^= 0xD0;
    n -= 0x45;
    *pByte = _rotr8(n, 2);
}

// 0x0000000140078490
static __declspec(noinline) void sub_0000000140078490(unsigned char* pByte)
{
    unsigned char n = _rotl8(*pByte, 2);
    n += 0x45;
    n ^= 0xD0;
    *pByte = _rotl8(n, 3);
}

extern Module_140255AD0* g_0000000141D68230;   // 0x0000000141D68230
extern Guard_140255AD0* g_0000000141D68208;   // 0x0000000141D68208
static const unsigned char g_0000000141717CC8[16] = { 0x0C, 0x05, 0x09, 0x02, 0x08, 0x01, 0x06, 0x03, 0x0F, 0x0E, 0x04, 0x07, 0x0B, 0x0D, 0x0A, 0x00 };
static const unsigned char g_0000000141717CE8[16] = { 0x0F, 0x05, 0x03, 0x07, 0x0A, 0x01, 0x06, 0x0B, 0x04, 0x02, 0x0E, 0x0C, 0x00, 0x0D, 0x09, 0x08 };
extern void* g_00000001417260D0[];   // 0x00000001417260D0

static inline unsigned char Encode_140255AD0(unsigned char nValue)
{
    const unsigned long long nMixed = (unsigned char)_rotl8((unsigned char)(_rotr8(nValue, 3) ^ 0xC7), 3) ^ 0xCEull;
    return (unsigned char)((g_0000000141717CC8[nMixed >> 4] << 4) | g_0000000141717CC8[nMixed & 0xF]);
}

static inline unsigned char Decode_140255AD0(unsigned char nValue)
{
    unsigned char nMixed = (unsigned char)((g_0000000141717CE8[nValue >> 4] << 4) | g_0000000141717CE8[nValue & 0xF]);
    nMixed ^= 0xCE;
    return _rotl8((unsigned char)(_rotr8(nMixed, 3) ^ 0xC7), 3);
}

// 0x0000000140255AD0
void sub_0000000140255AD0(Object_140255AD0* pObject, void* pValue)
{
    if (!pObject)
        return;

    if (pValue)
    {
        volatile unsigned char nCheck;
        const Module_140255AD0* pModule = g_0000000141D68230;
        if (!pModule)
            nCheck = 0xEF;
        else
            nCheck = Encode_140255AD0((const unsigned char*)pValue < pModule->pBase + pModule->nSize
                && (const unsigned char*)pValue >= pModule->pBase ? 0x69 : 0x68);
        sub_0000000140078480((unsigned char*)&nCheck);
        nCheck = (unsigned char)(nCheck + 4) - 4;
        sub_0000000140078490((unsigned char*)&nCheck);
        if (Decode_140255AD0(nCheck) == g_0000000141D68208->nExpected)
            *(volatile unsigned char*)nullptr;
    }

    Callback_140255AD0* pCallback = &pObject->tCallback;
    Callable_140255AD0* pCallable = pCallback->tTarget.bHeap ? (Callable_140255AD0*)(pCallback->tTarget.nValue & ~1ull)
                                                             : (Callable_140255AD0*)&pCallback->tTarget;
    if (pCallable)
    {
        pCallable->Destroy(false);
        sub_000000014005F1C0(&pCallback->tTarget);
    }
    pCallback->pValue = pValue;
    pCallback->tTarget.nValue = (unsigned long long)g_00000001417260D0;
}
