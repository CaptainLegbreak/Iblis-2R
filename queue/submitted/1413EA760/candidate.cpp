// Clear() of a lite message whose first field is a submessage (two strings, a repeated string and an int) and
// whose second is a string; the submessage's Clear() is inlined.
extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct ProtoString_1413B9650
{
    char* pData;   // 0x00
    long long nSize;   // 0x08
    long long nCapacity;   // 0x10

    void clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};
// the shared empty string
extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct UnknownString_1413EA760
{
    char* pData;   // 0x00
    unsigned long long nSize;   // 0x08

    void clear()
    {
        pData[0] = 0;
        nSize = 0;
    }
};

struct StringList_1413EA760
{
    ProtoString_1413B9650** ppItems;   // 0x00
    int nCount;   // 0x08

    void Clear()
    {
        for (int i = 0; i < nCount; ++i)
            ppItems[i]->clear();
        nCount = 0;
    }
};

struct Child_1413EA760
{
    void* pVtbl;   // 0x00
    UnknownString_1413EA760 tUnknown;   // 0x08
    char unk18[0x18];   // 0x18
    unsigned int nHasBits;   // 0x30
    int nCachedSize;   // 0x34
    ProtoString_1413B9650* pFirst;   // 0x38
    ProtoString_1413B9650* pSecond;   // 0x40
    StringList_1413EA760 tList;   // 0x48
    char unk58[8];   // 0x58
    int nValue;   // 0x60

    void Clear()
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
        if (nHasBits & 11u)
        {
            if (nHasBits & 0x1u)
            {
                if (pFirst != pEmpty)
                    pFirst->clear();
            }
            if ((unsigned char)(nHasBits >> 1) & 1)
            {
                if (pSecond != pEmpty)
                    pSecond->clear();
            }
            nValue = 0;
        }
        tList.Clear();
        memset(&nHasBits, 0, sizeof(nHasBits));
        tUnknown.clear();
    }
};

struct Message_1413EA760
{
    void* pVtbl;   // 0x00
    UnknownString_1413EA760 tUnknown;   // 0x08
    char unk18[0x18];   // 0x18
    unsigned int nHasBits;   // 0x30
    int nCachedSize;   // 0x34
    Child_1413EA760* pChild;   // 0x38
    ProtoString_1413B9650* pName;   // 0x40

    void Clear();
};

// 0x00000001413EA760
void Message_1413EA760::Clear()
{
    if (nHasBits & 3u)
    {
        ProtoString_1413B9650* pEmpty = g_0000000141DEAF58;
    {
        if (nHasBits & 0x1u)
        {
            if (pChild)
                pChild->Clear();
        }
        if ((unsigned char)(nHasBits >> 1) & 1)
        {
            if (pName != pEmpty)
                pName->clear();
        }
    }
    }
    memset(&nHasBits, 0, sizeof(nHasBits));
    tUnknown.clear();
}
