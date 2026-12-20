// Returns a one-entry list of string pairs naming the renderer API: ("Prism.Api", "Dx11") when the device kind is 2,
// otherwise ("Prism.Api", "Dx12").
extern "C" unsigned long long strlen(const char* szText);
#pragma intrinsic(strlen)

struct String_140035890
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_140035890(const char* szText);
};
void sub_000000014005CDA0(String_140035890* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDA0

// Builds the string from a C string (an empty one for "").
inline String_140035890::String_140035890(const char* szText)
{
    sub_000000014005CDA0(this, szText, *szText ? strlen(szText) : 0);
}

struct Pair_5EBA0
{
    String_140035890 first;         // 0x00
    String_140035890 second;        // 0x28
};
struct Range_5EBA0
{
    const Pair_5EBA0* first;
    const Pair_5EBA0* last;
};
struct Array_5EBA0
{
    Pair_5EBA0* data;
    unsigned long long size;
    unsigned long long capacity;
};
Array_5EBA0* sub_000000014005EBA0(Array_5EBA0* self, const Range_5EBA0* source);   // 0x000000014005EBA0

struct Pair_000000014005DA30;
void sub_000000014005DA30(Pair_000000014005DA30* pPair);   // 0x000000014005DA30
// iblis: differs the pair destructor is verified on its own view of the same two strings

struct Renderer_1405288B0
{
    char _unk0x00[8];
    unsigned char nKind;            // 0x08
};

// 0x00000001405288B0
Array_5EBA0* sub_00000001405288B0(Renderer_1405288B0* pRenderer, Array_5EBA0* pResult)
{
    const char* szApi = pRenderer->nKind == 2 ? "Dx11" : "Dx12";
    Pair_5EBA0 tPair = { String_140035890("Prism.Api"), String_140035890(szApi) };
    Range_5EBA0 tRange = { &tPair, &tPair + 1 };
    sub_000000014005EBA0(pResult, &tRange);
    sub_000000014005DA30((Pair_000000014005DA30*)&tPair);
    return pResult;
}
