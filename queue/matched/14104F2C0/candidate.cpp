struct Handler_14104F2C0
{
    unsigned char aUnknown00[0x10];
    void* pTarget;                  // 0x10
    unsigned char aUnknown18[0x38];
    int nType;                      // 0x50
};

void sub_000000014104F140(Handler_14104F2C0* pThis, void* pFirst, void* pSecond, int nValue);   // 0x000000014104F140
void sub_00000001410C51A0(Handler_14104F2C0* pThis, void* pFirst, void* pSecond, int nValue);   // 0x00000001410C51A0

inline bool IsDirectType_14104F2C0(int nType)
{
    return nType == 4 || nType == 5 || nType == 6 || nType == 7 || nType == 28 || nType == 30 || nType == 33;
}

inline bool IsHandledType_14104F2C0(int nType)
{
    return IsDirectType_14104F2C0(nType) || nType == 8 || nType == 9;
}

// Routes the event: mode 1 goes to the first handler for types 4-7, 28, 30 and 33; otherwise types 4-9, 28, 30 and
// 33 go to the second. Returns whether it was handled.
// 0x000000014104F2C0
bool sub_000000014104F2C0(Handler_14104F2C0* pThis, void* pFirst, void* pSecond, int nMode, int nValue)
{
    if (!pThis->pTarget)
        return false;
    if (nMode == 1 && IsDirectType_14104F2C0(pThis->nType))
    {
        sub_000000014104F140(pThis, pFirst, pSecond, nValue);
        return true;
    }
    if (IsHandledType_14104F2C0(pThis->nType))
    {
        sub_00000001410C51A0(pThis, pFirst, pSecond, nValue);
        return true;
    }
    return false;
}
