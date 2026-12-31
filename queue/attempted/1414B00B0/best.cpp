#include <string.h>
struct Report_1414B00B0
{
    unsigned char a00[0x30];
};
struct Part_1414B00B0 { unsigned long long n; };
struct Parts_1414B00B0 { void* a; void* b; void* c; void* d; void* e; void* f; };
struct Quad { void* p; };
struct PartS { Quad a, b, c, d, e, f; };
struct PartsC_1414B00B0
{
    void* a; void* b; void* c; void* d; void* e; void* f;
    PartsC_1414B00B0() : a(nullptr), b(nullptr), c(nullptr), d(nullptr), e(nullptr), f(nullptr) {}
    static void* operator new(unsigned long long, void* p) noexcept { return p; }
};
struct Entry_00000001414B0030
{
    unsigned char bActive;                      // 0x00
    char unk0x01;
    unsigned short nFirst;                      // 0x02
    unsigned short nSecond;                     // 0x04
    char a06[3];
    unsigned char nMode;                        // 0x09
    unsigned char bWide;                        // 0x0a
    char a0b[9];
    int nId;                                    // 0x14
    char a18[0x2350];
    Report_1414B00B0 aReports[2];               // 0x2368
    unsigned char* pCurrent;                    // 0x23c8
    unsigned char* pQueued;                     // 0x23d0
};
bool sub_00000001414B14F0(unsigned short nFirst, unsigned short nSecond);   // 0x00000001414B14F0
void sub_00000001414B0240(void* pA, void* pB, int nId);   // 0x00000001414B0240
int sub_00000001414B2940(int nId, unsigned char* pReport, unsigned short nSize, void (*pfnDone)(void*, void*, int));   // 0x00000001414B2940
__forceinline void Clear(unsigned char* p)
{
    PartS* const q = reinterpret_cast<PartS*>(p);
    memset(&q->a, 0, 8); q->b = q->a; q->c = q->a; q->d = q->a; q->e = q->a; q->f = q->a;
}
__forceinline unsigned char* TakeReport(Entry_00000001414B0030* pEntry, bool* pbFirst)
{
    unsigned char* p;
    if (!pEntry->pCurrent)
    {
        p = reinterpret_cast<unsigned char*>(&pEntry->aReports[0]);
        pEntry->pCurrent = p;
        Clear(p);
        *pbFirst = true;
    }
    else
    {
        p = pEntry->pQueued;
        if (!p)
        {
            p = reinterpret_cast<unsigned char*>(pEntry->pCurrent == reinterpret_cast<unsigned char*>(&pEntry->aReports[0]) ? &pEntry->aReports[1] : &pEntry->aReports[0]);
            pEntry->pQueued = p;
        }
        *pbFirst = false;
    }
    return p;
}
// Sends the pad its report: the trigger and rumble mode, and whether it is wired. Starts the write when none is under way,
// otherwise changes the one that waits.
// 0x00000001414B00B0
int sub_00000001414B00B0(Entry_00000001414B0030* pEntry, int nMode)
{
    int nResult = 0;
    if (!pEntry)
        return 0x8001002D;
    if (pEntry->bActive && sub_00000001414B14F0(pEntry->nFirst, pEntry->nSecond))
    {
        bool bFirst;
        unsigned char* const p = TakeReport(pEntry, &bFirst);
        if (!p)
            return 0x80010004;
        if (bFirst)
        {
            Clear(p);
            p[0] = 2;
            p[2] = 3;
            p[9] = static_cast<unsigned char>(nMode);
            if (nMode == 1)
                p[10] = 0x10;
            if (!pEntry->bWide)
                p[10] |= 0x80;
            nResult = sub_00000001414B2940(pEntry->nId, p, 0x30, sub_00000001414B0240);
        }
        else
        {
            p[2] |= 3;
            p[0] = 2;
            p[9] = static_cast<unsigned char>(nMode);
            if (nMode == 0)
                p[10] = 0;
            else if (nMode == 1)
                p[10] = 0x10;
            if (!pEntry->bWide)
                p[10] |= 0x80;
        }
    }
    if (nMode == 0)
        pEntry->nMode = 0;
    else if (nMode == 1)
        pEntry->nMode = 1;
    return nResult;
}
