// iblis: std:c++17
struct IAllocator_415AEB00;
struct IAllocator_415AEB00VTable
{
    void (*pReserved[4])();
    void (*pfFree)(IAllocator_415AEB00*, void*);           // +0x20
};
struct IAllocator_415AEB00
{
    const IAllocator_415AEB00VTable* pVTable;
};
IAllocator_415AEB00* FOG_GetAllocator();   // 0x0000000140B3AC60

struct String_1400357E0
{
    char* pData;                                // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;           // the top bit: the characters are in the local buffer
    char aBuffer[16];                           // 0x18

    __forceinline String_1400357E0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
    __forceinline ~String_1400357E0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    String_1400357E0(const char* pText, unsigned long long nLength);   // 0x000000014005CDB0
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
    __forceinline String_1400357E0& append(const String_1400357E0& t) { return append(t.pData, t.nSize); }
    String_1400357E0& assign(const char* pText, unsigned long long nLength);   // 0x00000001400648B0
    __forceinline unsigned long long size() const { return nSize; }
    __forceinline char* end() { return pData + size(); }
    __forceinline void push_back(char c)
    {
        const unsigned long long nNew = size() + 1;
        reserve(nNew);
        *end() = c;
        pData[nNew] = 0;
        nSize = nNew;
    }
};

// Goes into a folder: the name follows the path, or takes its place when it starts at the root or names a drive.
inline void AppendFolder_141476AC0(String_1400357E0& tPath, const String_1400357E0& tName)
{
    if (tName.nSize == 0)
        return;
    if (tName.pData[0] == '\\' || (tName.nSize > 1 && tName.pData[1] == ':'))
    {
        tPath.assign(tName.pData, tName.nSize);
        if (*(tPath.end() - 1) == '\\')
            return;
        tPath.push_back('\\');
    }
    else
    {
        tPath.append(tName.pData, tName.nSize);
        tPath.push_back('\\');
    }
}
String_1400357E0 sub_0000000141476AC0(bool bFirst);   // 0x0000000141476AC0
extern const char g_0000000141568C30[];   // 0x0000000141568C30

struct String_14007A040
{
    void MoveFrom(String_14007A040& tOther);   // 0x000000014007A040
};
__forceinline void Move(String_1400357E0& t, String_1400357E0& tFrom) { reinterpret_cast<String_14007A040&>(t).MoveFrom(reinterpret_cast<String_14007A040&>(tFrom)); }
struct StringArray_14005CB50
{
    String_1400357E0* pData;                    // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;

    ~StringArray_14005CB50();   // 0x000000014005CC40
};
struct StringView_14146EC00
{
    const char* pData;                          // 0x00
    unsigned long long nSize;                   // 0x08
};
__forceinline const StringView_14146EC00& ViewOf(const String_1400357E0& t) { return reinterpret_cast<const StringView_14146EC00&>(t); }
StringArray_14005CB50 sub_000000014146EC00(const StringView_14146EC00& tText, const StringView_14146EC00& tSeparators);   // 0x000000014146EC00
bool sub_0000000140B4D3A0(const char* szPath);   // 0x0000000140B4D3A0
unsigned long sub_0000000140B4D460(const char* szPath, bool bCreateParents);   // 0x0000000140B4D460
__forceinline bool IsRooted(const String_1400357E0& t) { return t.pData[0] == '\\' || (t.nSize > 1 && t.pData[1] == ':'); }
__forceinline String_1400357E0 operator+(const String_1400357E0& a, const String_1400357E0& b)
{
    String_1400357E0 t(a.pData, a.nSize);
    const String_1400357E0& r = t.append(b.pData, b.nSize);
    return String_1400357E0(r.pData, r.nSize);
}
__forceinline void AddSlash(String_1400357E0& t) { if (*(t.end() - 1) != '\\') t.push_back('\\'); }
__forceinline void MakeOne(const String_1400357E0& tFolder)
{
    if (!sub_0000000140B4D3A0(tFolder.pData))
        sub_0000000140B4D460(tFolder.pData, false);
}
// Makes each folder of a path in turn, the outermost first.
__forceinline void MakeAll(const String_1400357E0& tPath)
{
    String_1400357E0 tSlash(g_0000000141568C30, 0);
    tSlash.push_back('\\');
    const StringArray_14005CB50 aParts(sub_000000014146EC00(ViewOf(tPath), ViewOf(tSlash)));
    String_1400357E0 tMade(g_0000000141568C30, 0);
    const String_1400357E0* p = aParts.pData;
    const unsigned long long nParts = aParts.nSize;
    for (unsigned long long i = 0; i < nParts; ++i)
    {
        tMade.append(p[i] + tSlash);
        MakeOne(tMade);
    }
}
// Makes a folder and those that it lies in. A name that doesn't start at the root is a folder of the service's own.
// 0x0000000141476D80
void sub_0000000141476D80(const String_1400357E0& tFolder)
{
    if (tFolder.nSize == 0)
        return;
    String_1400357E0 tPath(tFolder.pData, tFolder.nSize);
    if (tPath.nSize == 0) {}   // no code of its own: it only makes the compiler meet the size first
    if (!IsRooted(tPath))
    {
        String_1400357E0 tBase(sub_0000000141476AC0(false));
        AppendFolder_141476AC0(tBase, tFolder);
        Move(tPath, tBase);
    }
    AddSlash(tPath);
    MakeAll(tPath);
}
