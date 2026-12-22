struct Handler_1410C5520
{
    unsigned char aUnknown00[0x10];
    void* pTarget;                  // 0x10
    unsigned char aUnknown18[0x38];
    int nType;                      // 0x50
};

struct Handler_14104F2C0;
void sub_00000001410C51A0(Handler_14104F2C0* pThis, void* pFirst, void* pSecond, int nValue);   // 0x00000001410C51A0

inline bool IsDirectType_1410C5520(int nType)
{
    return nType == 4 || nType == 5 || nType == 6 || nType == 7 || nType == 28 || nType == 30 || nType == 33;
}

inline bool IsHandledType_1410C5520(int nType)
{
    return IsDirectType_1410C5520(nType) || nType == 8 || nType == 9;
}

// Routes the event for the types it handles. Returns whether it was handled.
// 0x00000001410C5520
bool sub_00000001410C5520(Handler_1410C5520* pThis, void* pFirst, void* pSecond, int nMode, int nValue)
{
    if (!pThis->pTarget)
        return false;
    if (IsHandledType_1410C5520(pThis->nType))
    {
        sub_00000001410C51A0((Handler_14104F2C0*)pThis, pFirst, pSecond, nValue);
        return true;
    }
    return false;
}
