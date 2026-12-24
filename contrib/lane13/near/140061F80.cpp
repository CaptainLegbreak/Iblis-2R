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

extern int g_00000001418E5104;                          // 0x00000001418E5104
extern void* g_0000000141DD23B0;                        // 0x0000000141DD23B0
void* sub_0000000140759B70();                           // 0x0000000140759B70
void sub_000000014075B1E0(void* pUnused, void* pItem);  // 0x000000014075B1E0
char* sub_0000000140244490();                           // 0x0000000140244490
void sub_000000014007FCD0(void* pDst, void* pSrc);      // 0x000000014007FCD0
void sub_0000000140753D20();                            // 0x0000000140753D20
void sub_000000014006EBD0();                            // 0x000000014006EBD0

// 0x0000000140061F80
bool sub_0000000140061F80(ParamObj* pObj)
{
    if (g_00000001418E5104 == 0)
    {
        Entry120& rEntry = reinterpret_cast<SystemA*>(sub_0000000140759B70())->aEntries[pObj->nIndex];
        void** pEnd = rEntry.pData + rEntry.nCount;
        for (void** pCur = rEntry.pData; pCur != pEnd; ++pCur)
        {
            sub_000000014075B1E0(nullptr, *pCur);
        }
        rEntry.nCount = 0;
    }

    auto t1_66 = sub_0000000140244490();
sub_000000014007FCD0(t1_66 + 0x568, g_0000000141DD23B0);
    sub_0000000140753D20();
    sub_000000014006EBD0();
    return true;
}
