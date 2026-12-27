#include <string.h>

// The parts of rapidjson's value this function reads.
struct Value_1406285C0
{
    union
    {
        struct
        {
            unsigned int nSize;             // 0x00
            unsigned int nCapacity;         // 0x04
            void* pMembers;                 // 0x08, the top 16 bits hold the flags
        } o;
        struct
        {
            unsigned int nLength;           // 0x00
            unsigned int nHash;             // 0x04
            const char* pText;              // 0x08, the top 16 bits hold the flags
        } s;
        struct
        {
            char szText[14];                // 0x00
            unsigned short nFlags;          // 0x0E
        } f;
    };

    __forceinline const char* GetString() const
    {
        return (f.nFlags & 0x1000) ? f.szText : (const char*)((unsigned long long)s.pText & 0xFFFFFFFFFFFFull);
    }
};
struct Member_1406285C0
{
    Value_1406285C0 tName;                  // 0x00
    Value_1406285C0 tValue;                 // 0x10
};
struct MemberIterator
{
    const Member_1406285C0* p;
    __forceinline MemberIterator(const Member_1406285C0* q) : p(q) {}
    __forceinline MemberIterator& operator++() { ++p; return *this; }
    __forceinline const Member_1406285C0* operator->() const { return p; }
    __forceinline bool operator!=(const MemberIterator& o) const { return p != o.p; }
};
struct Object_1406285C0
{
    const Value_1406285C0* pValue;          // 0x00

    __forceinline MemberIterator MemberBegin() const { return (const Member_1406285C0*)((unsigned long long)pValue->o.pMembers & 0xFFFFFFFFFFFFull); }
    __forceinline MemberIterator MemberEnd() const { return MemberBegin().p + pValue->o.nSize; }
};

struct Table_1405F5FE0;
struct Entry_1405F5FE0
{
    const char* szName;                     // 0x00
    char unk0x08[0x08];
    long long nOffset;                      // 0x10
    Table_1405F5FE0* pType;                 // 0x18
    char unk0x20[0x08];
    long long nCountOffset;                 // 0x28, -1 for none
};
struct Table_1405F5FE0
{
    char unk0x00[0x10];
    Table_1405F5FE0* pNext;                 // 0x10
    Entry_1405F5FE0* pEntries;              // 0x18
    int nCount;                             // 0x20
};
__forceinline bool IsSameName(const char* szLeft, const char* szRight)
{
    int nLeft = (unsigned char)*szLeft++;
    unsigned char cRight = (unsigned char)*szRight++;
    int nRight = cRight;
    while (nLeft)
    {
        if (nLeft != nRight)
            return false;
        char cLeft = *szLeft++;
        nLeft = (unsigned char)cLeft;
        nRight = (unsigned char)*szRight++;
    }
    return nLeft == nRight;
}
// The recorded body of 0x00000001405F5FE0, in this unit so that the compiler sees that it writes no memory.
// 0x00000001405F5FE0
static __declspec(noinline) Entry_1405F5FE0* sub_00000001405F5FE0(Table_1405F5FE0* pTable, const char* szName)
{
    do
    {
        for (int i = 0; i < pTable->nCount; ++i)
        {
            if (IsSameName(pTable->pEntries[i].szName, szName))
                return &pTable->pEntries[i];
        }
        pTable = pTable->pNext;
    } while (pTable);
    return nullptr;
}
int sub_0000000140628120(char* pObject, Entry_1405F5FE0* pEntry, const Value_1406285C0* pValue, int nIndex, bool bUnused);   // 0x0000000140628120

// A table's own entry of that name, or the one of the tables it is built on.
__forceinline bool IsSameText(const char* szLeft, const char* szRight)
{
    int nLeft = (unsigned char)*szLeft++;
    int nRight = (unsigned char)*szRight++;
    while (nLeft && nLeft == nRight)
    {
        nLeft = (unsigned char)*szLeft++;
        nRight = (unsigned char)*szRight++;
    }
    return nLeft == nRight;
}
__forceinline Entry_1405F5FE0* FindEntry(Table_1405F5FE0* pTable, const char* szName)
{
    for (int i = 0; i < pTable->nCount; ++i)
    {
        if (IsSameText(pTable->pEntries[i].szName, szName))
            return &pTable->pEntries[i];
    }
    return pTable->pNext ? sub_00000001405F5FE0(pTable->pNext, szName) : nullptr;
}
__forceinline Entry_1405F5FE0* FindInner(Table_1405F5FE0* pTable, const char* szName)
{
    for (int i = 0; i < pTable->nCount; ++i)
    {
        if (IsSameName(pTable->pEntries[i].szName, szName))
            return &pTable->pEntries[i];
    }
    return pTable->pNext ? sub_00000001405F5FE0(pTable->pNext, szName) : nullptr;
}
inline void CopyText(char* szOut, unsigned long long nMax, const char* szText)
{
    unsigned long long nLength = strlen(szText);
    unsigned long long nCopy = nLength < nMax - 1 ? nLength : nMax - 1;
    memcpy(szOut, szText, nCopy);
    szOut[nCopy] = 0;
}
inline bool FindChar(char* szText, char cWanted, char** ppFound)
{
    while (*szText != cWanted)
    {
        if (!*szText)
        {
            *ppFound = nullptr;
            return false;
        }
        ++szText;
    }
    *ppFound = szText;
    return true;
}
inline char* FindChar(char* szText, char cWanted)
{
    char* pFound;
    if (FindChar(szText, cWanted, &pFound))
        return pFound;
    return nullptr;
}
inline void Load(char* pObject, Entry_1405F5FE0* pEntry, const Value_1406285C0* pValue)
{
    const int nCount = sub_0000000140628120(pObject, pEntry, pValue, 0, false);
    if (pEntry->nCountOffset != -1)
        *(int*)(pObject + pEntry->nCountOffset) = nCount;
}

// Sets the described fields of an object from the members of a JSON object; "field/name" reaches into a field that
// is itself described.
// 0x00000001406285C0
void sub_00000001406285C0(char* pObject, Table_1405F5FE0* pTable, const Object_1406285C0& tObject)
{
    if (!pTable)
        return;
    for (MemberIterator pMember = tObject.MemberBegin(); pMember != tObject.MemberEnd(); ++pMember)
    {
        if (Entry_1405F5FE0* pEntry = sub_00000001405F5FE0(pTable, pMember->tName.GetString()))
        {
            Load(pObject, pEntry, &pMember->tValue);
        }
        else
        {
            char szPath[0x400];
            CopyText(szPath, sizeof(szPath), pMember->tName.GetString());
            if (char* pSlash = FindChar(szPath, '/'))
            {
                *pSlash = 0;
                Entry_1405F5FE0* pOuter = FindEntry(pTable, szPath);
                if (pOuter && pOuter->pType)
                {
                    if (Entry_1405F5FE0* pInner = FindInner(pOuter->pType, pSlash + 1))
                        Load(pObject + pOuter->nOffset, pInner, &pMember->tValue);
                }
            }
        }
    }
}
