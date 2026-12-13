extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

struct Element_141182580
{
    void* p00;                              // 0x00
    void* p08;                              // 0x08
};

void sub_0000000140A7D770(Element_141182580* pElement);   // 0x0000000140A7D770

struct Array_141182580
{
    Element_141182580* pData;               // 0x00
    unsigned long long nSize;               // 0x08
};

struct Object_141182580
{
    void* pVtbl;                            // 0x00
    Array_141182580* pItems;                // 0x08
    unsigned int nFlags;                    // 0x10
    unsigned int n14;                       // 0x14
    unsigned int n18;                       // 0x18
    unsigned int n1C;                       // 0x1C
    unsigned int n20;                       // 0x20
    unsigned int n24;                       // 0x24
};

// 0x0000000141182580
void sub_0000000141182580(Object_141182580* pObject)
{
    if (pObject->nFlags & 0x3F)
    {
        memset(&pObject->n18, 0, 16);
    }
    pObject->nFlags = 0;
    Array_141182580* pItems = pObject->pItems;
    if (pItems)
    {
        for (int i = 0; i < pItems->nSize; ++i)
        {
            sub_0000000140A7D770(&pItems->pData[i]);
            pItems = pObject->pItems;
        }
        pItems->nSize = 0;
    }
}
