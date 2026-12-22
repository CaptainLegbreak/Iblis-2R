#include "D2R/BlzString.h"
struct Param2_140069E00 { unsigned long long value; };
String_140035890* sub_0000000140069E00(String_140035890* pString, const char* pText, Param2_140069E00 nCount_p);   // 0x0000000140069E00

struct Registry_140C062C0;
Registry_140C062C0* sub_0000000140C062C0();   // 0x0000000140C062C0
void sub_0000000140C158F0(void* pTarget, void* pValue, void* pUnused, bool bReset);   // 0x0000000140C158F0

struct Element_140C69840;
struct Array_140C69840
{
    Element_140C69840* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    Element_140C69840* sub_0000000140C69840(Element_140C69840* pWhere);   // 0x0000000140C69840
};

struct Key_140C66FF0
{
    int a;
    int b;
    int c;
};
struct Request_140C66FF0
{
    char pad00[0x18];
    Key_140C66FF0 tKey;                     // 0x18
    char pad24[0xA0 - 0x24];
};
struct Notice_140C66FF0
{
    int nType;                              // 0x00
    String_140035890 tText;                 // 0x08
};

__forceinline Request_140C66FF0* End_140C66FF0(Array_140C69840* pArray)
{
    return (Request_140C66FF0*)pArray->pData + pArray->nCount;
}
__forceinline Request_140C66FF0* Find_140C66FF0(Array_140C69840* pArray, const Key_140C66FF0& tKey)
{
    Request_140C66FF0* p = (Request_140C66FF0*)pArray->pData;
    Request_140C66FF0* pEnd = End_140C66FF0(pArray);
    for (; p != pEnd; ++p)
        if (p->tKey.a == tKey.a && p->tKey.b == tKey.b && p->tKey.c == tKey.c)
            break;
    return p;
}

struct Pending_140C66FF0
{
    char pad000[0x820];
    Array_140C69840 tRequests;              // 0x820
};

// Settles a pending request: finds the one whose key matches, and when a result code is given posts a notice (type 7,
// the request's text; code 10017 marks it as a reset) and drops the request.
// 0x0000000140C66FF0
void sub_0000000140C66FF0(Pending_140C66FF0* pThis, const Request_140C66FF0* pKey, int nCode)
{
    Array_140C69840* pRequests = &pThis->tRequests;
    Request_140C66FF0* pRequest = Find_140C66FF0(pRequests, pKey->tKey);
    if (pRequest == End_140C66FF0(pRequests) || !nCode)
        return;
    Notice_140C66FF0 tNotice;
    tNotice.nType = 7;
    sub_0000000140069E00(&tNotice.tText, *(const char**)((char*)pRequest + 0x28), Param2_140069E00{ *(unsigned long long*)((char*)pRequest + 0x30) });
    sub_0000000140C158F0((char*)sub_0000000140C062C0() + 0x50BAC0, &tNotice, nullptr, nCode == 0x2721);
    pRequests->sub_0000000140C69840((Element_140C69840*)pRequest);
}
