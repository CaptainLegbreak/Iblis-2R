// 0x000000014051E6F0  move constructor of an element: a name with a 60-character buffer, then a list
extern "C" void* __cdecl memcpy(void* pDest, const void* pSrc, unsigned long long nSize);
#pragma intrinsic(memcpy)

struct String_14005CEC0;
void sub_000000014005CEC0(String_14005CEC0* pString, unsigned long long nRequired);   // 0x000000014005CEC0

struct Name_14051E6F0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    char aBuffer[0x40];                         // 0x18

    Name_14051E6F0(Name_14051E6F0&& other)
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
            sub_000000014005CEC0((String_14005CEC0*)this, nLength);
            if (nLength)
                memcpy(pData, pOther, nLength);
            pData[nLength] = 0;
            nSize = nLength;
        }
    }
};

struct SmallVector_14059E590;
void Assign(SmallVector_14059E590* pThis, SmallVector_14059E590* pOther);   // 0x00000001401EBDB0

struct List_14051E6F0
{
    void* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10

    List_14051E6F0(List_14051E6F0&& tOther) : pData(nullptr), nSize(0), nCapacity(0)
    {
        Assign(reinterpret_cast<SmallVector_14059E590*>(this), reinterpret_cast<SmallVector_14059E590*>(&tOther));
    }
};

struct Element_14051E470
{
    Name_14051E6F0 tName;                   // 0x00
    List_14051E6F0 tList;                   // 0x58

    Element_14051E470(Element_14051E470&& tOther);
};

// 0x000000014051E6F0
Element_14051E470::Element_14051E470(Element_14051E470&& tOther)
    : tName(static_cast<Name_14051E6F0&&>(tOther.tName)), tList(static_cast<List_14051E6F0&&>(tOther.tList))
{
}
