struct VTable_140324790 { void* aSlots[16]; };
struct Alloc_140324790 { VTable_140324790* pVTable; void* Alloc(unsigned long long nSize, unsigned int nAlign); };
struct Ref_140324790 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); };
struct RefPair_140324790 { void* pFirst; Ref_140324790* pSecond; };
struct Entry_140324790 { const char* pName; const char* pRanges; unsigned long long nZero; unsigned long long nCap; unsigned char cTerm; unsigned char aPad[7]; };
struct Result_140324790 { void* pFirst; void* pSecond; };
extern "C" long _InterlockedExchangeAdd(volatile long* pAddend, long nValue);
extern "C" void* sub_0000000140BB4BD0();   // 0x0000000140BB4BD0
extern "C" void sub_000000014156E2CC(void* pGuard);   // 0x000000014156E2CC
extern "C" void sub_000000014156E12C(void* pFunc);   // 0x000000014156E12C
extern "C" void sub_000000014156E26C(void* pGuard);   // 0x000000014156E26C
extern "C" void sub_00000001415714E0(void* pDst, const void* pSrc, unsigned int nBytes);   // 0x00000001415714E0
extern "C" void sub_00000001403235E0(RefPair_140324790* pOut, const Entry_140324790* pEntry);   // 0x00000001403235E0
extern "C" void sub_0000000140326280(void* pDst, void* pSrc);   // 0x0000000140326280
extern "C" void sub_0000000140327030(void* pDst, void* pSrc);   // 0x0000000140327030
extern "C" void sub_00000001402A3A60(void* pValue);   // 0x00000001402A3A60
extern "C" void sub_000000014156DEB0();   // 0x000000014156DEB0
extern "C" int g_0000000141F8D8D8;                 // 0x0000000141F8D8D8
extern "C" Entry_140324790* g_0000000141F8D9D8;   // 0x0000000141F8D9D8
extern "C" unsigned long long g_0000000141F8D9E0;  // 0x0000000141F8D9E0
extern "C" unsigned long long g_0000000141F8D9E8;  // 0x0000000141F8D9E8
extern "C" void* g_0000000141F8D868;               // 0x0000000141F8D868


// 0x0000000140324790
void* sub_0000000140324790()
{
    if (g_0000000141F8D8D8 <= 0)
    {
        sub_000000014156E2CC(&g_0000000141F8D8D8);
        if (g_0000000141F8D8D8 == -1)
        {
            Alloc_140324790* pAlloc = (Alloc_140324790*)sub_0000000140BB4BD0();
            g_0000000141F8D9D8 = 0;
            g_0000000141F8D9E0 = 0;
            g_0000000141F8D9E8 = 0;
            Entry_140324790 entries[6];
                entries[0].pName = "Latin"; entries[0].pRanges = "A-Za-z\u00c0-\u00d6\u00d8-\u00f6\u00f8-\u017e\u0180-\u0188\u0190-\u0198\u01c0-\u0217"; entries[0].nZero = 0; entries[0].nCap = 0xf; entries[0].cTerm = 0;
                entries[1].pName = "Cyrillic"; entries[1].pRanges = "\u0400-\u04ff\u0500-\u052f"; entries[1].nZero = 0; entries[1].nCap = 0xf; entries[1].cTerm = 0;
                entries[2].pName = "Korean"; entries[2].pRanges = "\uac00-\ud7af"; entries[2].nZero = 0; entries[2].nCap = 0xf; entries[2].cTerm = 0;
                entries[3].pName = "CJK"; entries[3].pRanges = "\u3400-\u4dbf\u4e00-\u9fff\uf900-\ufaff"; entries[3].nZero = 0; entries[3].nCap = 0xf; entries[3].cTerm = 0;
                entries[4].pName = "Thai"; entries[4].pRanges = "\u0e00-\u0e7f"; entries[4].nZero = 0; entries[4].nCap = 0xf; entries[4].cTerm = 0;
                entries[5].pName = "Japanese"; entries[5].pRanges = "\u3041-\u3096\u30a0-\u30ff\u3400-\u4db5\u4e00-\u9fcb\uf900-\ufa6a"; entries[5].nZero = 0; entries[5].nCap = 0xf; entries[5].cTerm = 0;
            void* pData = pAlloc->Alloc(0xf0, 0x10);
            g_0000000141F8D9D8 = (Entry_140324790*)pData;
            g_0000000141F8D9E8 = 6;
            sub_00000001415714E0(pData, entries, 0xf0);
            g_0000000141F8D9E0 = 6;
            sub_000000014156E12C((void*)0x1415B3580);
            sub_000000014156E26C(&g_0000000141F8D8D8);
        }
    }
    unsigned long long nCount = g_0000000141F8D9E0;
    unsigned long long nMasked = nCount & 0x7fffffffffffffffULL;
    Result_140324790 result30 = { 0, 0 };
    Result_140324790 result48 = { 0, 0 };
    result30.pFirst = (void*)nCount;
    result30.pSecond = (void*)nMasked;
    Alloc_140324790* pAlloc = (Alloc_140324790*)sub_0000000140BB4BD0();
    RefPair_140324790* pPairs = (RefPair_140324790*)pAlloc->Alloc(nCount * 0x10, 0x10);
    for (unsigned long long i = 0; i < nCount; i++)
    {
        pPairs[i].pFirst = 0;
        pPairs[i].pSecond = 0;
    }
    Entry_140324790* pEntry = g_0000000141F8D9D8;
    Entry_140324790* pEnd = pEntry + nCount;
    RefPair_140324790* pOut = pPairs;
    for (; pEntry != pEnd; pEntry++)
    {
        RefPair_140324790 tmp = { 0, 0 };
        sub_00000001403235E0(&tmp, pEntry);
        pOut->pFirst = tmp.pFirst;
        Ref_140324790* pOld = pOut->pSecond;
        pOut->pSecond = tmp.pSecond;
        if (pOld != 0)
        {
            if (_InterlockedExchangeAdd((volatile long*)((char*)pOld + 8), -1) == 1)
                pOld->f2();
            if (_InterlockedExchangeAdd((volatile long*)((char*)pOld + 0xc), -1) == 1)
                pOld->f3();
        }
        pOut++;
    }
    sub_0000000140326280(&result48, &result30);
    g_0000000141F8D868 = (void*)0x141717548;
    sub_0000000140327030((void*)0x141F8D870, &result48);
    g_0000000141F8D868 = (void*)0x141732038;
    sub_00000001402A3A60(&result48);
    sub_00000001402A3A60(&result30);
    return g_0000000141F8D868;
}
