extern int g_0000000141D38140;   // 0x0000000141D38140

// An entry of the list: the object to hand on, then the 2 float(s) matched against the key.
struct Entry_14080BE00
{
    void* pObject;                          // 0x00
    float afKey[2];                        // 0x08
};

struct List_14080BE00
{
    Entry_14080BE00* pData;                        // 0x00
    unsigned int nCount;                    // 0x08
};

struct Self_14080BE00
{
    char pad00[0x08];
    void* pTarget;                          // 0x08
};

void sub_0000000140817440(void* pObject, void* pTarget);   // 0x0000000140817440

inline bool KeysEqual_14080BE00(const float* pA, const float* pB)
{
    for (unsigned int j = 0; j < 2; ++j)
    {
        if (pA[j] != pB[j])
            return false;
    }
    return true;
}

// Finds the first entry whose key equals the given one; unless it is the excluded index, hands its object to the target.
// 0x000000014080BE00
bool sub_000000014080BE00(Self_14080BE00* pSelf, const float* pKey, List_14080BE00 tList)
{
    for (unsigned int i = 0; i < tList.nCount; ++i)
    {
        if (KeysEqual_14080BE00(pKey, tList.pData[i].afKey))
        {
            if (i == g_0000000141D38140)
                return false;
            sub_0000000140817440(tList.pData[i].pObject, pSelf->pTarget);
            return true;
        }
    }
    return false;
}
