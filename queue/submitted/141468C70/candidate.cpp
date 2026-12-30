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


extern "C" unsigned long long strlen(const char* sz);
#pragma intrinsic(strlen)
__forceinline unsigned long long Length(const char* sz) { return *sz ? strlen(sz) : 0; }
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
};


extern "C" void __cdecl free(void* pMemory);   // 0x00000001414E8158
// iblis: differs the C library's own prototype
struct Array_A2CEF0;
void sub_00000001409B9FE0(Array_A2CEF0* pString, const wchar_t* pText, unsigned long long nLength);   // 0x00000001409B9FE0
struct String_0000000140B472D0
{
    wchar_t* pData;                             // 0x00
    unsigned long long nSize;                   // 0x08
    unsigned long long nCapacity : 63;          // 0x10
    unsigned long long bNotOwned : 1;
    wchar_t aBuffer[16];                        // 0x18

    __forceinline String_0000000140B472D0() : nSize(0)
    {
        pData = aBuffer;
        nCapacity = 15;
        bNotOwned = 1;
        *pData = 0;
    }
    __forceinline String_0000000140B472D0(const wchar_t* pText, unsigned long long nLength) { sub_00000001409B9FE0(reinterpret_cast<Array_A2CEF0*>(this), pText, nLength); }
    __forceinline ~String_0000000140B472D0()
    {
        if (!bNotOwned)
        {
            void* const pAllocation = pData;
            IAllocator_415AEB00* const pAllocator = FOG_GetAllocator();
            pAllocator->pVTable->pfFree(pAllocator, pAllocation);
        }
    }
    String_0000000140B472D0(String_0000000140B472D0&& other);   // 0x0000000140B472D0
    String_0000000140B472D0& sub_00000001410E6590(const wchar_t* pText, unsigned long long nLength);   // 0x00000001410E6590
    // iblis: differs it gives the text back, and this function uses that
};
// A value of a row.
struct Cell_141468C70
{
    const wchar_t* szText;                      // 0x00
};
String_0000000140B472D0 sub_0000000141468A60(const Cell_141468C70& tCell);   // 0x0000000141468A60
struct Row_141468C70
{
    Cell_141468C70* pCells;                     // 0x00
    unsigned long long nCells;                  // 0x08
};
struct Rows_141468C70
{
    Row_141468C70* pRows;                       // 0x00
    unsigned long long nRows;                   // 0x08
    unsigned long long nCapacity;               // 0x10
};
struct Array_141469C10
{
    Rows_141468C70 t;
    void* p18;                                  // not read here: the frame gives a result 0x50 bytes
    void* p20;

    ~Array_141469C10();   // 0x0000000141469C10
};
struct Node_1407529F0;
void sub_00000001407529F0(void* pTree, Node_1407529F0* pNode);   // 0x00000001407529F0
struct Columns_141468C70
{
    Node_1407529F0* pRoot;                      // 0x00
    void* p08; void* p10; bool b18; unsigned long long n20;

    __forceinline ~Columns_141468C70() { sub_00000001407529F0(this, pRoot); }
};
// What a query gave: the columns' names and the rows.
struct Result_141468C70
{
    Columns_141468C70 tColumns;                 // 0x00
    Array_141469C10 tRows;                      // 0x28

    Result_141468C70(const Result_141468C70& t);
};
struct Wmi_141468C70
{
    Result_141468C70 sub_000000014147E040(const String_0000000140B472D0& tQuery);   // 0x000000014147E040
};
// ATL's conversion from wide to narrow text.
struct CW2AEX
{
    char* m_psz;                                // 0x00
    char m_szBuffer[256];                       // 0x08

    __forceinline CW2AEX(const wchar_t* psz) : m_psz(m_szBuffer) { Init(psz); }
    void Init(const wchar_t* psz);   // 0x0000000141478890
    __forceinline operator char*() const { return m_psz; }
    __forceinline ~CW2AEX()
    {
        if (m_psz != m_szBuffer)
            free(m_psz);
    }
};
// The first value of the first row, or an empty text.
__forceinline String_0000000140B472D0 FirstOf(const Result_141468C70& tResult)
{
    return tResult.tRows.t.nRows != 0 && tResult.tRows.t.pRows[0].nCells != 0 ? sub_0000000141468A60(*tResult.tRows.t.pRows[0].pCells) : String_0000000140B472D0();
}
__forceinline String_0000000140B472D0 QueryText(Wmi_141468C70& tWmi, const wchar_t* sz, unsigned long long n)
{
    const Result_141468C70 tResult(tWmi.sub_000000014147E040(String_0000000140B472D0(sz, n)));
    return FirstOf(tResult);
}

__forceinline String_1400357E0 MakeText(const char* sz) { return String_1400357E0(sz, Length(sz)); }
__forceinline String_1400357E0 Narrow(const Cell_141468C70& tCell)
{
    return MakeText(CW2AEX(tCell.szText));
}

// The serial number of the disk that the machine starts from, or an empty text.
// 0x0000000141468C70
String_1400357E0 sub_0000000141468C70(Wmi_141468C70& tWmi)
{
    const String_0000000140B472D0& tDisk = QueryText(tWmi, L"SELECT Caption FROM Win32_BootConfiguration", 43);
    if (tDisk.nSize == 0)
        return String_1400357E0();
    const Result_141468C70 tResult(tWmi.sub_000000014147E040(String_0000000140B472D0(L"SELECT SerialNumber FROM Win32_DiskDrive WHERE Index = ", 55).sub_00000001410E6590(tDisk.pData, tDisk.nSize)));
    if (tResult.tRows.t.nRows != 0 && tResult.tRows.t.pRows[0].nCells != 0)
        return Narrow(*tResult.tRows.t.pRows[0].pCells);
    return String_1400357E0();
}
