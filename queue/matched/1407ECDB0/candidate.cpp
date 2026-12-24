inline void* operator new(unsigned long long, void* pWhere) { return pWhere; }
struct MemberInfo;
struct Array_1407ECDB0;
bool sub_00000001407E61B0(Array_1407ECDB0* pArray, unsigned int nCapacity);   // 0x00000001407E61B0

// An array of pointers to members.
struct MemberList
{
    MemberInfo** pData;                 // 0x00
    unsigned int nSize;                 // 0x08
    unsigned int nCapacity;             // 0x0C
};

// Describes one reflected class: its name, category, size and list of members.
struct ClassInfo
{
    const char* szName;                 // 0x00
    const char* szCategory;             // 0x08
    int nTitle;                         // 0x10
    int nDescription;                   // 0x14
    int nSize;                          // 0x18
    int n1C;                            // 0x1C
    MemberList tMembers;                // 0x20

    void AddMember(MemberInfo* pMember);
};

// 0x00000001407ECDB0
void ClassInfo::AddMember(MemberInfo* pMember)
{
    MemberList* pArray = &tMembers;
    const unsigned int nCount = pArray->nSize;
    const unsigned int nNewCount = nCount + 1;
    if (nCount >= pArray->nCapacity)
    {
        unsigned int nCapacity;
        if (!nNewCount)
        {
            nCapacity = nNewCount + 8;
        }
        else
        {
            nCapacity = nNewCount + 8 + (nNewCount >> 1);
            if (nCapacity < nNewCount)
            {
                return;
            }
        }
        if (!sub_00000001407E61B0((Array_1407ECDB0*)pArray, nCapacity))
        {
            return;
        }
    }
    MemberInfo** ppData = pArray->pData;
    pArray->nSize = nNewCount;
    new (&ppData[nCount]) MemberInfo*(pMember);
}
