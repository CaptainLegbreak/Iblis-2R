// 0x00000001404B03C0  move constructor of an element: a name with a 60-character buffer, then a list
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct String_1400357E0;
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
};

struct Name_1404B03C0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x40];                         // 0x18

    Name_1404B03C0(Name_1404B03C0&& other)
    {
        pData = aBuffer;
        nSize = 0;
        nCapacity = 15;
        bNotOwned = 1;
        aBuffer[0] = 0;
        char* pOther = other.pData;
        if (!other.bNotOwned)
        {
            pData = pOther;
            bNotOwned = 0;
            nSize = other.nSize;
            nCapacity = other.nCapacity;
            other.nCapacity = 0x3B;
            other.bNotOwned = 1;
        }
        else
        {
            unsigned long long nLength = other.nSize;
            nCapacity = 0x3B;
            bNotOwned = 1;
            ((String_1400357E0*)this)->reserve(nLength);
            if (nLength)
                memcpy(pData, pOther, nLength);
            pData[nLength] = 0;
            nSize = nLength;
        }
    }
};

struct Array_1401A97E0;
void Assign(Array_1401A97E0* pThis, Array_1401A97E0* pOther);   // 0x00000001401A97E0

struct List_1404B03C0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    List_1404B03C0(List_1404B03C0&& tOther) : pData(nullptr), nSize(0), nCapacity(0)
    {
        Assign(reinterpret_cast<Array_1401A97E0*>(this), reinterpret_cast<Array_1401A97E0*>(&tOther));
    }
};

struct Element_1404B0140
{
    Name_1404B03C0 tName;                   // 0x00
    List_1404B03C0 tList;                   // 0x58

    Element_1404B0140(Element_1404B0140&& tOther);
};

// 0x00000001404B03C0
Element_1404B0140::Element_1404B0140(Element_1404B0140&& tOther)
    : tName(static_cast<Name_1404B03C0&&>(tOther.tName)), tList(static_cast<List_1404B03C0&&>(tOther.tList))
{
}
