#include "D2R/BlzString.h"
void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020
extern const char g_0000000141718C80[];   // 0x0000000141718C80

struct Array_1406B4820;
void sub_00000001406B4820(Array_1406B4820* pThis);   // 0x00000001406B4820
struct Array_1406B4820
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned int nCapacity;                 // 0x10
    Array_1406B4820() : pData(0), nSize(0), nCapacity(0) {}
    ~Array_1406B4820() { sub_00000001406B4820(this); }

};

// The error a generic-resource request reports to its callback.
struct ResourceError_140BB0A80
{
    const void* volatile pVtbl;             // 0x00
    String_1400357E0 tMessage;              // 0x08
    unsigned long long n30;                 // 0x30
    Array_1406B4820 tDetails;               // 0x38

    ResourceError_140BB0A80() : pVtbl(g_0000000141718C80) { n30 = 0; }
    ~ResourceError_140BB0A80() { pVtbl = g_0000000141718C80; }
};

struct Callback_140BB0A80
{
    virtual void Slot0();
    virtual void Invoke(const int& nCode, ResourceError_140BB0A80& tError);
};

// A callback held inline, or on the heap with the low bit of the first word set.
struct Function_140BB0A80
{
    union
    {
        unsigned long long nWord;
        unsigned char bHeap : 1;
    };

    Callback_140BB0A80* Get()
    {
        if (bHeap)
            return (Callback_140BB0A80*)(nWord & ~1ull);
        return (Callback_140BB0A80*)this;
    }
};

// 0x0000000140BB0A80
void sub_0000000140BB0A80(void* pContext, long long nError, void* pReserved, Function_140BB0A80* pCallback)
{
    sub_0000000140B57020("s_genericResourceHeader", 4, "<>", 0, "OnGenericResourceError error: %lld, message: %s", nError, "[INTERNAL] GenericResource - RPC error");
    int nCode = 1;
    ResourceError_140BB0A80 tError;
    pCallback->Get()->Invoke(nCode, tError);
}
