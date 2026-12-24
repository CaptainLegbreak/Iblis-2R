extern int g_0000000141C48F60;   // 0x0000000141C48F60

// An entry of the list: the object to hand on, then the part that is matched against the key.
struct Entry_14079A640
{
    void* pObject;                          // 0x00
    char tMatch[0x50];                      // 0x08
};

struct List_14079A640
{
    Entry_14079A640* pData;                 // 0x00
    unsigned int nCount;                    // 0x08
};

struct Self_14079A640
{
    char pad00[0x08];
    void* pTarget;                          // 0x08
};

struct SmallArray_14078C1A0;
bool sub_000000014078C1A0(const SmallArray_14078C1A0* pLeft, const SmallArray_14078C1A0* pOther);   // 0x000000014078C1A0
struct Writer_1407A6320;
void sub_00000001407A6320(const char* szText, Writer_1407A6320* pWriter);   // 0x00000001407A6320

// Finds the first entry that matches the key; unless it is the excluded index, hands its object to the target.
// 0x000000014079A640
bool sub_000000014079A640(Self_14079A640* pSelf, void* pKey, List_14079A640 tList)
{
    for (unsigned int i = 0; i < tList.nCount; ++i)
    {
        if (sub_000000014078C1A0((const SmallArray_14078C1A0*)tList.pData[i].tMatch, (const SmallArray_14078C1A0*)pKey))
        {
            if (i == g_0000000141C48F60)
                return false;
            sub_00000001407A6320((const char*)tList.pData[i].pObject, (Writer_1407A6320*)pSelf->pTarget);
            return true;
        }
    }
    return false;
}
