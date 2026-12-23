# extras: named value ctor, With(Settings), Category(), Annotations
def names(s):
    k='    NumberSettings(const NumberSettings& tOther);   // 0x0000000140F075D0\n'; assert k in s
    s=s.replace(k,'''    NumberSettings(const char* szName, int nValue) : Settings(&tEntries) { tEntries.PushBack(Entry(szName, nValue)); }
'''+k+'''''',1)
    i=s.index('struct EntryArray\n{'); j=s.index('struct Entry',i-400)
    s=s[:j]+'''// A name for one value of a member.
struct Entry
{
    const char* szName;                 // 0x00
    int nValue;                         // 0x08

    Entry(const char* szNameIn, int nValueIn) : szName(szNameIn), nValue(nValueIn) {}
};
struct Array_140816520;
bool sub_0000000140816520(Array_140816520* pArray, unsigned int nCount);   // 0x0000000140816520
'''+s[i:]
    s=s.replace('''    EntryArray() : pData(0), nSize(0), nCapacity(0) {}
''','''    EntryArray() : pData(0), nSize(0), nCapacity(0) {}
    void PushBack(const Entry& tEntry)
    {
        unsigned int nOld = nSize;
        if (nOld >= nCapacity)
        {
            unsigned int nNeeded = nOld + 1;
            unsigned int nNew;
            if (!nNeeded)
                nNew = nNeeded + 8;
            else
            {
                nNew = nNeeded + 8 + (nNeeded >> 1);
                if (nNew < nNeeded)
                    return;
            }
            if (!sub_0000000140816520((Array_140816520*)this, nNew))
                return;
        }
        nSize = nOld + 1;
        new (&pData[nOld]) Entry(tEntry);
    }
''',1)
    return s
def cat(s):
    s=s.replace('    template <class T>\n    __forceinline MemberInfo* Add(','''    // Names the category that the class's next members are listed under.
    MemberInfo* Category(const char* szNameIn)
    {
        pClass->szCategory = szNameIn;
        return this;
    }

    template <class T>
    __forceinline MemberInfo* Add(''',1)
    import re
    return re.sub(r'    pLast->pClass->szCategory = ("(?:[^"\\\\]|\\\\.)*");',r'    pLast = pLast->Category(\1);',s)
ANN='    MemberInfo* sub_0000000140F80050(const char* szNameIn, void* pValueIn);   // 0x0000000140F80050\n'
def ann(s,off):
    s=s.replace('    // Joins the settings with the member',ANN+'\n    // Joins the settings with the member',1)
    return s.replace('    pClass->Finish(','    pLast = pLast->sub_0000000140F80050("Annotations", pObject + 0x%X);\n    pClass->Finish('%off,1)
