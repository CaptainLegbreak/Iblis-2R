#include "D2R/BlzString.h"
struct Param2_1400648B0 { unsigned long long value; };
String_1400357E0* sub_00000001400648B0(String_1400357E0* pString, const char* pText, Param2_1400648B0 nCount_p);   // 0x00000001400648B0

struct Registry_140B8B7B0;
Registry_140B8B7B0* sub_0000000140B8B7B0();   // 0x0000000140B8B7B0
void sub_0000000140B9AC30(void* pTarget, void* pValue, void* pUnused, bool bReset);   // 0x0000000140B9AC30

struct Element_140BEE3F0;
struct Array_140BEE3F0
{
    Element_140BEE3F0* pData;               // 0x00
    unsigned long long nCount;              // 0x08
    Element_140BEE3F0* sub_0000000140BEE3F0(Element_140BEE3F0* pWhere);   // 0x0000000140BEE3F0
};

struct Key_140BEBBE0
{
    int a;
    int b;
    int c;
};
struct Request_140BEBBE0
{
    char pad00[0x18];
    Key_140BEBBE0 tKey;                     // 0x18
    char pad24[0xA0 - 0x24];
};
struct Notice_140BEBBE0
{
    int nType;                              // 0x00
    String_1400357E0 tText;                 // 0x08
};

__forceinline Request_140BEBBE0* End_140BEBBE0(Array_140BEE3F0* pArray)
{
    return (Request_140BEBBE0*)pArray->pData + pArray->nCount;
}
__forceinline Request_140BEBBE0* Find_140BEBBE0(Array_140BEE3F0* pArray, const Key_140BEBBE0& tKey)
{
    Request_140BEBBE0* p = (Request_140BEBBE0*)pArray->pData;
    Request_140BEBBE0* pEnd = End_140BEBBE0(pArray);
    for (; p != pEnd; ++p)
        if (p->tKey.a == tKey.a && p->tKey.b == tKey.b && p->tKey.c == tKey.c)
            break;
    return p;
}

struct Pending_140BEBBE0
{
    char pad000[0x820];
    Array_140BEE3F0 tRequests;              // 0x820
};

// Settles a pending request: finds the one whose key matches, and when a result code is given posts a notice (type 7,
// the request's text; code 10017 marks it as a reset) and drops the request.
// 0x0000000140BEBBE0
void sub_0000000140BEBBE0(Pending_140BEBBE0* pThis, const Request_140BEBBE0* pKey, int nCode)
{
    Array_140BEE3F0* pRequests = &pThis->tRequests;
    Request_140BEBBE0* pRequest = Find_140BEBBE0(pRequests, pKey->tKey);
    if (pRequest == End_140BEBBE0(pRequests) || !nCode)
        return;
    Notice_140BEBBE0 tNotice;
    tNotice.nType = 7;
    sub_00000001400648B0(&tNotice.tText, *(const char**)((char*)pRequest + 0x28), Param2_1400648B0{ *(unsigned long long*)((char*)pRequest + 0x30) });
    sub_0000000140B9AC30((char*)sub_0000000140B8B7B0() + 0x50BAC0, &tNotice, nullptr, nCode == 0x2721);
    pRequests->sub_0000000140BEE3F0((Element_140BEE3F0*)pRequest);
}
