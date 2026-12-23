#include <atomic>
enum Place_140812810 { Place };
inline void* operator new(unsigned long long, void* pMemory, Place_140812810) noexcept { return pMemory; }
inline void operator delete(void*, void*, Place_140812810) noexcept {}

struct Object_140812810
{
    virtual void Slot0();
    virtual void Delete();
    std::atomic<int> nRefs;                    // 0x08
};

// A counted reference to an object.
struct Link_140812810
{
    Object_140812810* pObject;            // 0x00

    Link_140812810() : pObject(nullptr) {}
    Link_140812810(const Link_140812810& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            ++pObject->nRefs;
    }
    ~Link_140812810()
    {
        Object_140812810* p = pObject;
        if (p && p->nRefs-- == 1)
            p->Delete();
    }
};

struct Index_140812810
{
    unsigned int nValue;                    // 0x00
};
extern Index_140812810 g_0000000141D38140;   // 0x0000000141D38140
// iblis: differs the invalid index is a one-member class; the compiler reads it again at every compare

struct Links_140812810;
void sub_00000001407F7DC0(Links_140812810* pArray);   // 0x00000001407F7DC0
bool sub_00000001407EA450(Links_140812810* pArray, unsigned int nCapacity);   // 0x00000001407EA450

struct Links_140812810
{
    Link_140812810* pData;            // 0x00
    unsigned int nCount;                    // 0x08
    unsigned int nCapacity;                 // 0x0C

    bool Grow(unsigned int nWanted)
    {
        unsigned int nGrown;
        if (!nWanted)
            nGrown = nWanted + 8;
        else
        {
            nGrown = nWanted + 8 + (nWanted >> 1);
            if (nGrown < nWanted)
                return false;
        }
        return sub_00000001407EA450(this, nGrown);
    }
    Index_140812810 PushBack()
    {
        const unsigned int nIndex = nCount;
        const unsigned int nNewCount = nIndex + 1;
        if (nIndex >= nCapacity)
        {
            if (!Grow(nNewCount))
                return g_0000000141D38140;
        }
        Link_140812810* pNew = pData + nIndex;
        nCount = nNewCount;
        new (pNew, Place) Link_140812810();
        return Index_140812810{ nIndex };
    }
    Link_140812810* End() { return pData + nCount; }
    Link_140812810& Last() { return End()[-1]; }
    Link_140812810 PopBack()
    {
        const unsigned int nOld = nCount;
        const unsigned int nLast = nOld - 1;
        Link_140812810 tLast(pData[nLast]);
        (pData + nOld - 1)->~Link_140812810();
        nCount = nLast;
        return tLast;
    }
};

unsigned int sub_00000001408176E0_ParseLink(const char* pText, unsigned int nLength, void* pType, unsigned int* pUid, unsigned int* pErrors);   // 0x00000001408176E0

inline bool IsBlank(char c) { return (unsigned char)(c - 1) <= 0x1F; }

// Reads a "{a, b, ..}" list of links. Returns the number of characters read, 0 on an error.
// 0x0000000140812810
unsigned int sub_0000000140812810(const char* pText, unsigned int nLength, void* pType, unsigned int* pFlags, Links_140812810* pValues)
{
    if (pText[0] != '{')
        return 0;
    unsigned int i = 1;
    sub_00000001407F7DC0(pValues);
    while (pText[i] && pText[i] != '}')
    {
        while (IsBlank(pText[i]))
            ++i;
        if (pText[i] == '}')
            break;
        Index_140812810 tIndex = pValues->PushBack();
        if (tIndex.nValue == g_0000000141D38140.nValue)
            return 0;
        const unsigned int nRead = sub_00000001408176E0_ParseLink(pText + i, nLength - i, nullptr, (unsigned int*)&pValues->pData[pValues->nCount - 1], pFlags);
        if (!nRead)
        {
            pValues->PopBack();
            return 0;
        }
        i += nRead;
        while (IsBlank(pText[i]))
            ++i;
        if (pText[i] == ',')
            ++i;
    }
    return i;
}
