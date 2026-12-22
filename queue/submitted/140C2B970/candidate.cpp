#include "D2R/BlzString.h"
void sub_0000000140BD1C10(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140BD1C10
extern const char g_0000000141805B80[];   // 0x0000000141805B80

struct Array_140724520;
void sub_0000000140724520(Array_140724520* pThis);   // 0x0000000140724520
struct Array_140724520
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned int nCapacity;                 // 0x10
    Array_140724520() : pData(0), nSize(0), nCapacity(0) {}
    ~Array_140724520() { sub_0000000140724520(this); }

};

// The error a generic-resource request reports to its callback.
struct ResourceError_140C2B970
{
    const void* volatile pVtbl;             // 0x00
    String_140035890 tMessage;              // 0x08
    unsigned long long n30;                 // 0x30
    Array_140724520 tDetails;               // 0x38

    ResourceError_140C2B970() : pVtbl(g_0000000141805B80) { n30 = 0; }
    ~ResourceError_140C2B970() { pVtbl = g_0000000141805B80; }
};

struct Callback_140C2B970
{
    virtual void Slot0();
    virtual void Invoke(const int& nCode, ResourceError_140C2B970& tError);
};

// A callback held inline, or on the heap with the low bit of the first word set.
struct Function_140C2B970
{
    union
    {
        unsigned long long nWord;
        unsigned char bHeap : 1;
    };

    Callback_140C2B970* Get()
    {
        if (bHeap)
            return (Callback_140C2B970*)(nWord & ~1ull);
        return (Callback_140C2B970*)this;
    }
};

// 0x0000000140C2B970
void sub_0000000140C2B970(void* pContext, long long nError, void* pReserved, Function_140C2B970* pCallback)
{
    sub_0000000140BD1C10("s_genericResourceHeader", 4, "<>", 0, "OnGenericResourceError error: %lld, message: %s", nError, "[INTERNAL] GenericResource - RPC error");
    int nCode = 1;
    ResourceError_140C2B970 tError;
    pCallback->Get()->Invoke(nCode, tError);
}
