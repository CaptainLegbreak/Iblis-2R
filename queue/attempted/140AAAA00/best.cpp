#include <cstring>
struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlign);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140B3AC60();   // 0x0000000140B3AC60
struct String_1400357E0
{
    void reserve(unsigned long long nRequired);   // 0x000000014005CEA0
    String_1400357E0& append(const char* pText, unsigned long long nLength);   // 0x000000014005EEE0
};
struct View_140AAAA00
{
    const char* pData;                      // 0x00
    unsigned long long nSize;               // 0x08
};
// Text with room for a path of 154 characters in itself.
struct PathText_140AAAA00
{
    char* pData;                            // 0x00
    unsigned long long nSize;               // 0x08
    unsigned long long nCapacity;           // 0x10
    char aBuffer[0x9A];                     // 0x18

    __forceinline PathText_140AAAA00(const View_140AAAA00& t)
    {
        nSize = 0;
        pData = aBuffer;
        *pData = 0;
        nCapacity = 0x800000000000009Aull;
        const unsigned long long nLength = t.nSize;
        const char* pText = t.pData;
        reinterpret_cast<String_1400357E0*>(this)->reserve(nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
    __forceinline void Set(const char* pText, unsigned long long nLength)
    {
        reinterpret_cast<String_1400357E0*>(this)->reserve(nLength);
        if (nLength)
            memcpy(pData, pText, nLength);
        pData[nLength] = 0;
        nSize = nLength;
    }
    __forceinline ~PathText_140AAAA00()
    {
        if (!(nCapacity & 0x8000000000000000ull))
        {
            char* pOld = pData;
            sub_0000000140B3AC60()->Free(pOld);
        }
    }
};
void sub_0000000140AAAB30(PathText_140AAAA00* pPath);   // 0x0000000140AAAB30
struct Client_140AB3B60;
struct FileMeta_140AB3B60
{
    int nFlags;                             // 0x00
    char pad04[0x7C];
};
unsigned char sub_0000000140AB3B60(Client_140AB3B60* pClient, const char* szPath, FileMeta_140AB3B60* pMeta, int nFlags);   // 0x0000000140AB3B60
struct Storage_140AAAA00
{
    char pad00[8];
    View_140AAAA00 tRoot;                    // 0x08
    char pad18[0x88 - 0x18];
    Client_140AB3B60* pClient;              // 0x88
};

// Whether the storage has a file of that name.
// 0x0000000140AAAA00
int sub_0000000140AAAA00(Storage_140AAAA00* pThis, const View_140AAAA00* pName)
{
    int nResult = 0;
    PathText_140AAAA00 tPath(pThis->tRoot);
    reinterpret_cast<String_1400357E0*>(&tPath)->append(pName->pData, pName->nSize);
    sub_0000000140AAAB30(&tPath);
    FileMeta_140AB3B60 tMeta;
    if (sub_0000000140AB3B60(pThis->pClient, tPath.pData, &tMeta, 1) == 0 && tMeta.nFlags) nResult = 1;
    return nResult;
}
