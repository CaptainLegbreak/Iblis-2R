float sub_0000000141005740(void* pCurve);   // 0x0000000141005740

struct Type_1410389C0 { char _unk0x00[0x78]; float f78; };
struct Data_1410389C0 { char _unk0x00[0x10]; Type_1410389C0* pType; };
struct Other_1410389C0 { char _unk0x00[0x58]; float f58; };

struct Object_1410389C0
{
    char _unk0x00[0x30];
    char aCurve[0x20];                      // 0x30
    bool bCached;                           // 0x50
    float fCached;                          // 0x54
    char _unk0x58[0x98 - 0x58];
    Data_1410389C0* pData;                  // 0x98
    char _unk0xA0[0x08];
    Other_1410389C0** ppOther;              // 0xA8
};

inline float Max_1410389C0(float a, float b) { return a < b ? b : a; }
inline float Min_1410389C0(float a, float b) { return b < a ? b : a; }

// 0x00000001410389C0
float sub_00000001410389C0(Object_1410389C0* pThis)
{
    float fBase = pThis->pData->pType->f78;
    float fValue;
    if (pThis->bCached)
        fValue = pThis->fCached;
    else
    {
        fValue = sub_0000000141005740(pThis->aCurve);
        pThis->fCached = fValue;
        pThis->bCached = true;
    }
    return Min_1410389C0(Max_1410389C0(0.0f, fValue + fBase + (*pThis->ppOther)->f58), 1.0f);
}
