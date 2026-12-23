#!/bin/bash
# usage: mktwin.sh VA16 CALLEE16 LOCKOFF CUROFF COUNT
VA=$1; CAL=$2; LOCK=$3; CUR=$4; N=$5
P=sub_$VA
PAD1=$(printf '0x%X' $((CUR - 0x18)))
PAD2=$(printf '0x%X' $((LOCK - CUR - 8)))
cat <<CPP
struct _RTL_SRWLOCK { void* Ptr; };
extern "C" __declspec(dllimport) void AcquireSRWLockExclusive(_RTL_SRWLOCK* pLock);
extern "C" __declspec(dllimport) void ReleaseSRWLockExclusive(_RTL_SRWLOCK* pLock);

struct ${P}_Entry
{
    unsigned char aUnk00[0x38];
    int nState;                             // 0x38
    unsigned char aUnk3C[0x4];
};

struct ${P}_Array
{
    ${P}_Entry* pData;      // 0x00
    long long nCount;                       // 0x08
};

struct ${P}_Object
{
    unsigned char aUnk000[0x8];
    ${P}_Array tEntries;    // 0x008
    unsigned char aUnk018[$PAD1];
    long long nCurrent;                     // $CUR
    unsigned char aUnkPad[$PAD2];
    _RTL_SRWLOCK tLock;                     // $LOCK
};

void sub_$CAL(${P}_Array* pArray, int nCount);   // 0x$CAL

// 0x$VA
bool $P(${P}_Object* pThis)
{
    AcquireSRWLockExclusive(&pThis->tLock);
    if (!pThis->tEntries.nCount)
        sub_$CAL(&pThis->tEntries, $N);
    bool bResult = pThis->tEntries.pData[pThis->nCurrent].nState == 2;
    ReleaseSRWLockExclusive(&pThis->tLock);
    return bResult;
}
CPP
