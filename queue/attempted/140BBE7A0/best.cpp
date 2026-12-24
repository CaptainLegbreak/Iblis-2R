// Returns the name of the entry with the lowest rank in the owner's list (an empty string when there is none).
#include <algorithm>
#include <cstring>

struct String_1400357E0;
void sub_000000014005CDB0(String_1400357E0* pString, const char* pText, unsigned long long nLength);   // 0x000000014005CDB0

struct String_1400357E0
{
    char* pData;                    // 0x00
    unsigned long long nSize;       // 0x08
    unsigned long long nCapacity;   // 0x10  top bit: pData is the local buffer
    char aBuffer[16];               // 0x18

    String_1400357E0(const char* szText)
    {
        unsigned long long nLength = 0;
        if (*szText)
        {
            while (szText[nLength])
                ++nLength;
        }
        sub_000000014005CDB0(this, szText, nLength);
    }
};

struct Entry_140BBE7A0
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual const char* GetName() = 0;
    virtual int GetRank() = 0;
};

struct List_140BBE7A0
{
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual int GetCount() = 0;
    virtual Entry_140BBE7A0** GetEntries() = 0;
};

struct Source_140BBE7A0
{
    virtual void Slot00() = 0;
    virtual void Slot01() = 0;
    virtual void Slot02() = 0;
    virtual void Slot03() = 0;
    virtual void Slot04() = 0;
    virtual void Slot05() = 0;
    virtual void Slot06() = 0;
    virtual void Slot07() = 0;
    virtual void Slot08() = 0;
    virtual void Slot09() = 0;
    virtual void Slot0A() = 0;
    virtual void Slot0B() = 0;
    virtual void Slot0C() = 0;
    virtual void Slot0D() = 0;
    virtual void Slot0E() = 0;
    virtual void Slot0F() = 0;
    virtual List_140BBE7A0* GetList() = 0;
};

struct Owner_140BBE7A0
{
    void* p00;                              // 0x00
    Source_140BBE7A0* pSource;              // 0x08

    String_1400357E0 GetLowestRankName();
};

// 0x0000000140BBE7A0
String_1400357E0 Owner_140BBE7A0::GetLowestRankName()
{
    List_140BBE7A0* pList = pSource->GetList();
    if (pList)
    {
        int nCount = pList->GetCount();
        if (nCount && pList->GetEntries())
        {
            Entry_140BBE7A0** ppBegin = pList->GetEntries();
            if (ppBegin)
            {
                Entry_140BBE7A0** ppEnd = ppBegin + nCount;
                Entry_140BBE7A0** ppBest = std::min_element(ppBegin, ppEnd,
                    [](Entry_140BBE7A0* const& pA, Entry_140BBE7A0* const& pB) { int nA = pA->GetRank(); return nA < pB->GetRank(); });
                if (ppBest != ppEnd)
                    return String_1400357E0((*ppBest)->GetName());
            }
        }
    }
    return String_1400357E0("");
}
