extern "C" void* memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)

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

inline void ClearUnknown_141219ED0(UnknownSet_140719330*& rpUnknown)
{
    if (rpUnknown)
    {
        for (int i = 0; i < rpUnknown->nCount; ++i)
            sub_0000000140A7D770(&rpUnknown->pFields[i]);
        rpUnknown->nCount = 0;
    }
}

struct Sub_141219ED0;
void sub_00000001411788A0(Sub_141219ED0* pMessage);   // 0x00000001411788A0
struct Repeated_141219ED0
{
    void* p00;
    void* p08;
    void* p10;
};
void sub_00000001407245B0(Repeated_141219ED0* pRepeated);   // 0x00000001407245B0

struct Message_141219ED0
{
    void* pVtbl;                            // 0x00
    UnknownSet_140719330* pUnknown;         // 0x08
    unsigned int nHasBits;                  // 0x10
    int nCachedSize;                        // 0x14
    Repeated_141219ED0 items;               // 0x18
    long long nValue;                       // 0x30
    Sub_141219ED0* pSub;                    // 0x38
};

// 0x0000000141219ED0
void sub_0000000141219ED0(Message_141219ED0* pThis)
{
    if (pThis->nHasBits & 6)
    {
        pThis->nValue = 0;
        if (static_cast<bool>((pThis->nHasBits >> 2) & 1) && pThis->pSub)
            sub_00000001411788A0(pThis->pSub);
    }
    sub_00000001407245B0(&pThis->items);
    memset(&pThis->nHasBits, 0, sizeof(pThis->nHasBits));
    ClearUnknown_141219ED0(pThis->pUnknown);
}
