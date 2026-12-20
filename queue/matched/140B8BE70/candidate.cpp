// libcurl's Curl_ssl_push_certinfo (Curl_ssl_push_certinfo_len inlined): appends "label:value" to certificate
// certnum's list; on failure frees the whole list and returns 27 (CURLE_OUT_OF_MEMORY).
#include <cstring>

typedef void (*FreeFunc)(void* pMemory);
extern FreeFunc gpfn_0000000141997548;   // 0x0000000141997548
typedef void* (*AllocFunc_140B7A880)(unsigned long long nSize);
extern AllocFunc_140B7A880 gpfn_0000000141998558;   // 0x0000000141998558

int sub_0000000140B966C0(char* pBuffer, unsigned long long nCapacity, const char* szFormat, ...);   // 0x0000000140B966C0

struct ListNode_140B7A880
{
    void* pData;                   // 0x00
    ListNode_140B7A880* pNext;     // 0x08
};
ListNode_140B7A880* sub_0000000140B7A880(ListNode_140B7A880* pHead, void* pData);   // 0x0000000140B7A880

struct Easy_140B8BE70
{
    char pad0000[0x1350];
    ListNode_140B7A880** ppCertInfo;    // 0x1350 (info.certs.certinfo)
};

inline void SlistFreeAll_140B8BE70(ListNode_140B7A880* pList)
{
    ListNode_140B7A880* pNext;
    ListNode_140B7A880* pItem;
    if (!pList)
        return;
    pItem = pList;
    do
    {
        pNext = pItem->pNext;
        gpfn_0000000141997548(pItem->pData);
        pItem->pData = nullptr;
        gpfn_0000000141997548(pItem);
        pItem = pNext;
    } while (pNext);
}

inline int PushCertInfoLen_140B8BE70(Easy_140B8BE70* pData, int nCertNum, const char* szLabel, const char* pValue, unsigned long long nValueLen)
{
    char* szOutput;
    ListNode_140B7A880* pNew;
    int nResult = 0;
    unsigned long long nLabelLen = strlen(szLabel);
    unsigned long long nOutLen = nLabelLen + 1 + nValueLen + 1;

    szOutput = (char*)gpfn_0000000141998558(nOutLen);
    if (!szOutput)
        return 27;

    sub_0000000140B966C0(szOutput, nOutLen, "%s:", szLabel);
    memcpy(&szOutput[nLabelLen + 1], pValue, nValueLen);
    szOutput[nLabelLen + 1 + nValueLen] = 0;

    pNew = sub_0000000140B7A880(pData->ppCertInfo[nCertNum], szOutput);
    if (!pNew)
    {
        gpfn_0000000141997548(szOutput);
        SlistFreeAll_140B8BE70(pData->ppCertInfo[nCertNum]);
        nResult = 27;
    }
    pData->ppCertInfo[nCertNum] = pNew;
    return nResult;
}

// 0x0000000140B8BE70
int sub_0000000140B8BE70(Easy_140B8BE70* pData, int nCertNum, const char* szLabel, const char* szValue)
{
    unsigned long long nValueLen = strlen(szValue);
    return PushCertInfoLen_140B8BE70(pData, nCertNum, szLabel, szValue, nValueLen);
}
