struct VTable_1402DB2A0 { void* aSlots[16]; };
struct Alloc_1402DB2A0 { VTable_1402DB2A0* pVTable; void* Alloc(unsigned long long nSize, unsigned int nAlign); };
struct Ref_1402DB2A0 { virtual void f0(); virtual void f1(); virtual void f2(); virtual void f3(); };
struct RefPair_1402DB2A0 { void* pFirst; Ref_1402DB2A0* pSecond; };
struct Entry_1402DB2A0 { const char* pName; const char* pRanges; unsigned long long nZero; unsigned long long nCap; unsigned char cTerm; unsigned char aPad[7]; };
struct Result_1402DB2A0 { void* pFirst; void* pSecond; };
extern "C" long _InterlockedExchangeAdd(volatile long* pAddend, long nValue);
extern "C" void* sub_0000000140B3AC60();   // 0x0000000140B3AC60
extern "C" void sub_00000001414DFC8C(void* pGuard);   // 0x00000001414DFC8C
extern "C" void sub_00000001414DFAEC(void* pFunc);   // 0x00000001414DFAEC
extern "C" void sub_00000001414DFC2C(void* pGuard);   // 0x00000001414DFC2C
extern "C" void sub_00000001414E2EA0(void* pDst, const void* pSrc, unsigned int nBytes);   // 0x00000001414E2EA0
extern "C" void sub_00000001402DA0F0(RefPair_1402DB2A0* pOut, const Entry_1402DB2A0* pEntry);   // 0x00000001402DA0F0
extern "C" void sub_00000001402DCD90(void* pDst, void* pSrc);   // 0x00000001402DCD90
extern "C" void sub_00000001402DDB40(void* pDst, void* pSrc);   // 0x00000001402DDB40
extern "C" void sub_000000014025BD10(void* pValue);   // 0x000000014025BD10
extern "C" void sub_00000001414DF870();   // 0x00000001414DF870
extern "C" int g_0000000141E9E4C8;                 // 0x0000000141E9E4C8
extern "C" Entry_1402DB2A0* g_0000000141E9E5C8;   // 0x0000000141E9E5C8
extern "C" unsigned long long g_0000000141E9E5D0;  // 0x0000000141E9E5D0
extern "C" unsigned long long g_0000000141E9E5D8;  // 0x0000000141E9E5D8
extern "C" void* g_0000000141E9E458;               // 0x0000000141E9E458


// 0x00000001402DB2A0
void* sub_00000001402DB2A0()
{
    if (g_0000000141E9E4C8 <= 0)
    {
        sub_00000001414DFC8C(&g_0000000141E9E4C8);
        if (g_0000000141E9E4C8 == -1)
        {
            Alloc_1402DB2A0* pAlloc = (Alloc_1402DB2A0*)sub_0000000140B3AC60();
            g_0000000141E9E5C8 = 0;
            g_0000000141E9E5D0 = 0;
            g_0000000141E9E5D8 = 0;
            Entry_1402DB2A0 entries[6];
                entries[0].pName = "Latin"; entries[0].pRanges = "A-Za-z\u00c0-\u00d6\u00d8-\u00f6\u00f8-\u017e\u0180-\u0188\u0190-\u0198\u01c0-\u0217"; entries[0].nZero = 0; entries[0].nCap = 0xf; entries[0].cTerm = 0;
                entries[1].pName = "Cyrillic"; entries[1].pRanges = "\u0400-\u04ff\u0500-\u052f"; entries[1].nZero = 0; entries[1].nCap = 0xf; entries[1].cTerm = 0;
                entries[2].pName = "Korean"; entries[2].pRanges = "\uac00-\ud7af"; entries[2].nZero = 0; entries[2].nCap = 0xf; entries[2].cTerm = 0;
                entries[3].pName = "CJK"; entries[3].pRanges = "\u3400-\u4dbf\u4e00-\u9fff\uf900-\ufaff"; entries[3].nZero = 0; entries[3].nCap = 0xf; entries[3].cTerm = 0;
                entries[4].pName = "Thai"; entries[4].pRanges = "\u0e00-\u0e7f"; entries[4].nZero = 0; entries[4].nCap = 0xf; entries[4].cTerm = 0;
                entries[5].pName = "Japanese"; entries[5].pRanges = "\u3041-\u3096\u30a0-\u30ff\u3400-\u4db5\u4e00-\u9fcb\uf900-\ufa6a"; entries[5].nZero = 0; entries[5].nCap = 0xf; entries[5].cTerm = 0;
            void* pData = pAlloc->Alloc(0xf0, 0x10);
            g_0000000141E9E5C8 = (Entry_1402DB2A0*)pData;
            g_0000000141E9E5D8 = 6;
            sub_00000001414E2EA0(pData, entries, 0xf0);
            g_0000000141E9E5D0 = 6;
            sub_00000001414DFAEC((void*)0x141524E00);
            sub_00000001414DFC2C(&g_0000000141E9E4C8);
        }
    }
    unsigned long long nCount = g_0000000141E9E5D0;
    unsigned long long nMasked = nCount & 0x7fffffffffffffffULL;
    Result_1402DB2A0 result30 = { 0, 0 };
    Result_1402DB2A0 result48 = { 0, 0 };
    result30.pFirst = (void*)nCount;
    result30.pSecond = (void*)nMasked;
    Alloc_1402DB2A0* pAlloc = (Alloc_1402DB2A0*)sub_0000000140B3AC60();
    RefPair_1402DB2A0* pPairs = (RefPair_1402DB2A0*)pAlloc->Alloc(nCount * 0x10, 0x10);
    for (unsigned long long i = 0; i < nCount; i++)
    {
        pPairs[i].pFirst = 0;
        pPairs[i].pSecond = 0;
    }
    Entry_1402DB2A0* pEntry = g_0000000141E9E5C8;
    Entry_1402DB2A0* pEnd = pEntry + nCount;
    RefPair_1402DB2A0* pOut = pPairs;
    for (; pEntry != pEnd; pEntry++)
    {
        RefPair_1402DB2A0 tmp = { 0, 0 };
        sub_00000001402DA0F0(&tmp, pEntry);
        pOut->pFirst = tmp.pFirst;
        Ref_1402DB2A0* pOld = pOut->pSecond;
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
    sub_00000001402DCD90(&result48, &result30);
    g_0000000141E9E458 = (void*)0x14162B7F8;
    sub_00000001402DDB40((void*)0x141E9E460, &result48);
    g_0000000141E9E458 = (void*)0x1416459D0;
    sub_000000014025BD10(&result48);
    sub_000000014025BD10(&result30);
    return g_0000000141E9E458;
}
