// 0x00000001401368B0: splits text into a linked list of lines (each at most 200 characters, the first line
// skipped), counting them in *pCount.
#include <new>
extern "C" void* __cdecl memset(void*, int, unsigned long long);
extern "C" void* __cdecl memcpy(void*, const void*, unsigned long long);
extern "C" unsigned long long __cdecl strlen(const char*);
#pragma intrinsic(memset, memcpy, strlen)

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Alloc(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};

struct DefaultAllocator_140BB4BD0 : IAllocator_415AEB00
{
    void Slot0() override;   // 0x000000014064AC10
    void* Alloc(unsigned long long nSize, unsigned long long nAlignment) override;   // 0x0000000140BB4A70
    void Slot2() override;   // 0x0000000140BB4AB0
    void Slot3() override;   // 0x0000000140BB4B20
    void Free(void* pMemory) override;   // 0x0000000140BB4B60
    virtual void Slot5();   // 0x0000000140BB4BA0
};

extern DefaultAllocator_140BB4BD0 g_0000000142093230;   // 0x0000000142093230

__forceinline IAllocator_415AEB00* sub_0000000140BB4BD0()
{
    static IAllocator_415AEB00* volatile s_pAllocator = new (&g_0000000142093230) DefaultAllocator_140BB4BD0();
    return s_pAllocator;
}

struct Line_1401368B0
{
    char* szText;
    Line_1401368B0* pNext;
};

static __forceinline void ReadLine(const char*& pText, char* szLine)
{
    memset(szLine, 0, 200);
    unsigned long long i = 0;
    do
    {
        char c = *pText++;
        if (c == '\n')
            break;
        szLine[i++] = c;
    } while (i < 200);
}

// 0x00000001401368B0
Line_1401368B0* sub_00000001401368B0(const char* pText, int* pCount)
{
    Line_1401368B0* pHead = nullptr;
    Line_1401368B0* pPrev = nullptr;
    *pCount = 0;
    int bFirst = 1;
    if (*pText)
    {
        do
        {
            char szLine[200];
            ReadLine(pText, szLine);
            Line_1401368B0* pLine = static_cast<Line_1401368B0*>(sub_0000000140BB4BD0()->Alloc(sizeof(Line_1401368B0), 16));
            if (bFirst == 1)
            {
                bFirst = 0;
                ReadLine(pText, szLine);
            }
            unsigned long long nLength = strlen(szLine);
            unsigned long long nSize = nLength + 1;
            char* szText = static_cast<char*>(sub_0000000140BB4BD0()->Alloc(nSize, 16));
            pLine->szText = szText;
            if (nSize)
            {
                memcpy(szText, szLine, nLength);
                szText[nLength] = 0;
            }
            pLine->pNext = nullptr;
            if (pPrev)
                pPrev->pNext = pLine;
            else
                pHead = pLine;
            ++*pCount;
            pPrev = pLine;
        } while (*pText);
    }
    return pHead;
}
