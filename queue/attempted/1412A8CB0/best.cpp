struct ProtoString_1413B9650
{
    char* pData;                // 0x00
    unsigned long long nSize;   // 0x08
};

extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

extern ProtoString_1413B9650* g_0000000141DEAF58;   // 0x0000000141DEAF58

struct UnknownField_140719330
{
    long long a[2];
};
void sub_0000000140A7D770(UnknownField_140719330* pField);   // 0x0000000140A7D770

struct UnknownSet_140719330
{
    UnknownField_140719330* pFields;   // 0x00
    unsigned long long nCount;         // 0x08
};

inline void ClearUnknown_1412A8CB0(UnknownSet_140719330*& rpUnknown)
{
    if (rpUnknown)
    {
        for (int i = 0; i < rpUnknown->nCount; ++i)
            sub_0000000140A7D770(&rpUnknown->pFields[i]);
        rpUnknown->nCount = 0;
    }
}

struct Message_1412A8CB0
{
    void* pVtbl;                            // 0x00
    UnknownSet_140719330* pUnknown;         // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    ProtoString_1413B9650* pName;           // 0x18
    long long nValue;                       // 0x20
};

// 0x00000001412A8CB0
void sub_00000001412A8CB0(Message_1412A8CB0* pThis)
{
    if (pThis->nHasBits & 7)
    {
        memset(&pThis->nValue, 0, sizeof(pThis->nValue));
        if (pThis->nHasBits & 1)
        {
            ProtoString_1413B9650* pName = pThis->pName;
            if (pName != g_0000000141DEAF58)
            {
                pName->pData[0] = 0;
                pName->nSize = 0;
            }
        }
    }
    memset(&pThis->nHasBits, 0, sizeof(pThis->nHasBits));
    ClearUnknown_1412A8CB0(pThis->pUnknown);
}
