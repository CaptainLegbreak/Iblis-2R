#include <atomic>
enum Place_1407A16F0 { Place };
inline void* operator new(unsigned long long, void* pMemory, Place_1407A16F0) noexcept { return pMemory; }
inline void operator delete(void*, void*, Place_1407A16F0) noexcept {}

struct Object_1407A16F0
{
    virtual void Slot0();
    virtual void Delete();
    std::atomic<int> nRefs;                    // 0x08
};

// A counted reference to an object.
struct Link_1407A16F0
{
    Object_1407A16F0* pObject;            // 0x00

    Link_1407A16F0() : pObject(nullptr) {}
    Link_1407A16F0(const Link_1407A16F0& tOther) : pObject(tOther.pObject)
    {
        if (pObject)
            ++pObject->nRefs;
    }
    ~Link_1407A16F0()
    {
        Object_1407A16F0* p = pObject;
        if (p && p->nRefs-- == 1)
            p->Delete();
    }
};

struct Index_1407A16F0
{
    unsigned int nValue;                    // 0x00
};
extern Index_1407A16F0 g_0000000141C48F60;   // 0x0000000141C48F60
// iblis: differs the invalid index is a one-member class; the compiler reads it again at every compare

struct Links_1407A16F0;
void sub_0000000140786CA0(Links_1407A16F0* pArray);   // 0x0000000140786CA0
bool sub_0000000140779330(Links_1407A16F0* pArray, unsigned int nCapacity);   // 0x0000000140779330

struct Links_1407A16F0
{
    Link_1407A16F0* pData;            // 0x00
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
        return sub_0000000140779330(this, nGrown);
    }
    Index_1407A16F0 PushBack()
    {
        const unsigned int nIndex = nCount;
        const unsigned int nNewCount = nIndex + 1;
        if (nIndex >= nCapacity)
        {
            if (!Grow(nNewCount))
                return g_0000000141C48F60;
        }
        Link_1407A16F0* pNew = pData + nIndex;
        nCount = nNewCount;
        new (pNew, Place) Link_1407A16F0();
        return Index_1407A16F0{ nIndex };
    }
    Link_1407A16F0* End() { return pData + nCount; }
    Link_1407A16F0& Last() { return End()[-1]; }
    Link_1407A16F0 PopBack()
    {
        const unsigned int nOld = nCount;
        const unsigned int nLast = nOld - 1;
        Link_1407A16F0 tLast(pData[nLast]);
        (pData + nOld - 1)->~Link_1407A16F0();
        nCount = nLast;
        return tLast;
    }
};

unsigned int sub_00000001407A65C0_ParseLink(const char* pText, unsigned int nLength, void* pType, unsigned int* pUid, unsigned int* pErrors);   // 0x00000001407A65C0

inline bool IsBlank(char c) { return (unsigned char)(c - 1) <= 0x1F; }

// Reads a "{a, b, ..}" list of links. Returns the number of characters read, 0 on an error.
// 0x00000001407A16F0
unsigned int sub_00000001407A16F0(const char* pText, unsigned int nLength, void* pType, unsigned int* pFlags, Links_1407A16F0* pValues)
{
    if (pText[0] != '{')
        return 0;
    unsigned int i = 1;
    sub_0000000140786CA0(pValues);
    while (pText[i] && pText[i] != '}')
    {
        while (IsBlank(pText[i]))
            ++i;
        if (pText[i] == '}')
            break;
        Index_1407A16F0 tIndex = pValues->PushBack();
        if (tIndex.nValue == g_0000000141C48F60.nValue)
            return 0;
        const unsigned int nRead = sub_00000001407A65C0_ParseLink(pText + i, nLength - i, nullptr, (unsigned int*)&pValues->pData[pValues->nCount - 1], pFlags);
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
