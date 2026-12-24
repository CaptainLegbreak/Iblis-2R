// iblis: std:c++17
struct Entry120
{
    void* p0;
    void** pData;
    unsigned long long nCount;
    char pad[0x120 - 0x18];
};

struct SystemA
{
    char pad[0x98];
    Entry120 aEntries[1];
};

struct ParamObj
{
    char pad[0xC];
    unsigned int nIndex;
};

extern int g_00000001419D40E4;                          // 0x00000001419D40E4
extern void* g_0000000141EC1688;                        // 0x0000000141EC1688
void* sub_00000001407CA910();                           // 0x00000001407CA910
void sub_00000001407CBED0(void* pUnused, void* pItem);  // 0x00000001407CBED0
char* sub_000000014028B4C0();                           // 0x000000014028B4C0
void sub_000000014008F610(void* pDst, void* pSrc);      // 0x000000014008F610
void sub_00000001407C48F0();                            // 0x00000001407C48F0
void sub_0000000140078B10();                            // 0x0000000140078B10

// 0x0000000140067170
bool sub_0000000140067170(ParamObj* pObj)
{
    if (g_00000001419D40E4 == 0)
    {
        Entry120& rEntry = reinterpret_cast<SystemA*>(sub_00000001407CA910())->aEntries[pObj->nIndex];
        void** pEnd = rEntry.pData + rEntry.nCount;
        for (void** pCur = rEntry.pData; pCur != pEnd; ++pCur)
        {
            sub_00000001407CBED0(nullptr, *pCur);
        }
        rEntry.nCount = 0;
    }

    auto t1_66 = sub_000000014028B4C0();
sub_000000014008F610(t1_66 + 0x568, g_0000000141EC1688);
    sub_00000001407C48F0();
    sub_0000000140078B10();
    return true;
}
