extern int g_0000000141D38140;   // 0x0000000141D38140

// An entry of the list: the object to hand on, then the part that is matched against the key.
struct Entry_14080B760
{
    void* pObject;                          // 0x00
    char tMatch[0x50];                      // 0x08
};

struct List_14080B760
{
    Entry_14080B760* pData;                 // 0x00
    unsigned int nCount;                    // 0x08
};

struct Self_14080B760
{
    char pad00[0x08];
    void* pTarget;                          // 0x08
};

struct SmallArray_1407FD2C0;
bool sub_00000001407FD2C0(const SmallArray_1407FD2C0* pLeft, const SmallArray_1407FD2C0* pOther);   // 0x00000001407FD2C0
struct Writer_140817440;
void sub_0000000140817440(const char* szText, Writer_140817440* pWriter);   // 0x0000000140817440

// Finds the first entry that matches the key; unless it is the excluded index, hands its object to the target.
// 0x000000014080B760
bool sub_000000014080B760(Self_14080B760* pSelf, void* pKey, List_14080B760 tList)
{
    for (unsigned int i = 0; i < tList.nCount; ++i)
    {
        if (sub_00000001407FD2C0((const SmallArray_1407FD2C0*)tList.pData[i].tMatch, (const SmallArray_1407FD2C0*)pKey))
        {
            if (i == g_0000000141D38140)
                return false;
            sub_0000000140817440((const char*)tList.pData[i].pObject, (Writer_140817440*)pSelf->pTarget);
            return true;
        }
    }
    return false;
}
