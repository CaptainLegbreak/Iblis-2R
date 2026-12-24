float sub_0000000140F81470(void* pCurve);   // 0x0000000140F81470

struct Type_140FB46F0 { char _unk0x00[0x78]; float f78; };
struct Data_140FB46F0 { char _unk0x00[0x10]; Type_140FB46F0* pType; };
struct Other_140FB46F0 { char _unk0x00[0x58]; float f58; };

struct Object_140FB46F0
{
    char _unk0x00[0x30];
    char aCurve[0x20];                      // 0x30
    bool bCached;                           // 0x50
    float fCached;                          // 0x54
    char _unk0x58[0x98 - 0x58];
    Data_140FB46F0* pData;                  // 0x98
    char _unk0xA0[0x08];
    Other_140FB46F0** ppOther;              // 0xA8
};

inline float Max_140FB46F0(float a, float b) { return a < b ? b : a; }
inline float Min_140FB46F0(float a, float b) { return b < a ? b : a; }

// 0x0000000140FB46F0
float sub_0000000140FB46F0(Object_140FB46F0* pThis)
{
    float fBase = pThis->pData->pType->f78;
    float fValue;
    if (pThis->bCached)
        fValue = pThis->fCached;
    else
    {
        fValue = sub_0000000140F81470(pThis->aCurve);
        pThis->fCached = fValue;
        pThis->bCached = true;
    }
    return Min_140FB46F0(Max_140FB46F0(0.0f, fValue + fBase + (*pThis->ppOther)->f58), 1.0f);
}
