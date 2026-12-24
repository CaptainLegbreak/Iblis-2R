struct Handler_141041250
{
    unsigned char aUnknown00[0x10];
    void* pTarget;                  // 0x10
    unsigned char aUnknown18[0x38];
    int nType;                      // 0x50
};

struct Handler_140FCAFF0;
void sub_0000000141040ED0(Handler_140FCAFF0* pThis, void* pFirst, void* pSecond, int nValue);   // 0x0000000141040ED0

inline bool IsDirectType_141041250(int nType)
{
    return nType == 4 || nType == 5 || nType == 6 || nType == 7 || nType == 28 || nType == 30 || nType == 33;
}

inline bool IsHandledType_141041250(int nType)
{
    return IsDirectType_141041250(nType) || nType == 8 || nType == 9;
}

// Routes the event for the types it handles. Returns whether it was handled.
// 0x0000000141041250
bool sub_0000000141041250(Handler_141041250* pThis, void* pFirst, void* pSecond, int nMode, int nValue)
{
    if (!pThis->pTarget)
        return false;
    if (IsHandledType_141041250(pThis->nType))
    {
        sub_0000000141040ED0((Handler_140FCAFF0*)pThis, pFirst, pSecond, nValue);
        return true;
    }
    return false;
}
