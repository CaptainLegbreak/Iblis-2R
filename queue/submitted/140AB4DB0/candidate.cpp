#include <string.h>

void sub_0000000140B57020(const char* szCategory, int nLevel, const char* szFunction, int nLine, const char* szFormat, ...);   // 0x0000000140B57020

struct Header_140AB4DB0
{
    char* pName;                            // 0x00
    void* p08;                              // 0x08
    void* p10;                              // 0x10
};

struct HeaderList_140AB4DB0
{
    void* pAllocator;                       // 0x00
    Header_140AB4DB0* pData;                // 0x08
    unsigned int nCount;                    // 0x10
    unsigned int nCapacity;                 // 0x14

    unsigned int Size() const { return nCount; }
    Header_140AB4DB0& operator[](unsigned int nIndex) { return pData[nIndex]; }
};

inline bool IsSpace(int c)
{
    return c == 32 || c == 9 || c == 10 || c == 11 || c == 12 || c == 13;
}

inline const char* StrChrImpl(const char* sz, char c)
{
    for (; *sz != c; ++sz)
    {
        if (!*sz)
            return nullptr;
    }
    return sz;
}

inline char* StrChr(char* sz, char c)
{
    return const_cast<char*>(StrChrImpl(sz, c));
}

// Reads a text of values separated by '|' whose first line names the columns.
struct PsvReader_140AB4DB0
{
    virtual ~PsvReader_140AB4DB0();
    virtual void Slot1();
    virtual bool BeginRow();
    virtual bool OnColumn(char* pText, int nLength, Header_140AB4DB0* pHeader);

    void* p08;                              // 0x08
    HeaderList_140AB4DB0 tHeaders;          // 0x10
    char unk0x28[0x58 - 0x28];
    int nLine;                              // 0x58

    bool sub_0000000140AB4DB0(char* pText, int nLength);
};

// The text of the line that is left, and the column it belongs to. As plain locals the compiler gives the column and the
// "last column" flag each other's register; nothing shows whether the original had such types, so they are non-original.
struct TextCursor_140AB4DB0
{
    char* p;
};

struct ColumnIndex_140AB4DB0
{
    unsigned int n;
};

// Splits one line into its columns, trims the spaces around each value and hands it on together with its header. An
// empty line is fine; a line with too many or too few columns is logged and refused.
// 0x0000000140AB4DB0
bool PsvReader_140AB4DB0::sub_0000000140AB4DB0(char* pLine, int nLength)
{
    if (!nLength)
        return true;
    if (!BeginRow())
        return false;
    ColumnIndex_140AB4DB0 tColumn = {0};
    TextCursor_140AB4DB0 tText = {pLine};
    for (; *tText.p != 0; ++tColumn.n)
    {
        if (tColumn.n >= tHeaders.Size())
        {
            sub_0000000140B57020("tact", 4, "<>", 0, "Too many columns in PSV file on line %u", nLine);
            return false;
        }
        while (*tText.p && IsSpace(*tText.p))
            ++tText.p;
        char* const pBegin = tText.p;
        bool bLast = false;
        tText.p = StrChr(tText.p, '|');
        char* pEnd = tText.p;
        if (!tText.p)
        {
            tText.p = pBegin + strlen(pBegin);
            pEnd = tText.p;
            bLast = true;
        }
        else
        {
            *tText.p = 0;
            ++tText.p;
        }
        for (; pEnd > pBegin && IsSpace(pEnd[-1]); --pEnd)
            pEnd[-1] = 0;
        if (!OnColumn(pBegin, (int)(pEnd - pBegin), &tHeaders[tColumn.n]))
            return false;
        if (bLast)
            break;
    }
    if (tColumn.n != tHeaders.Size() - 1)
    {
        sub_0000000140B57020("tact", 4, "<>", 0, "Missing columns in PSV file on line %u", nLine);
        return false;
    }
    return true;
}
