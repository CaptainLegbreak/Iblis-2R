// plain
#include <string.h>
extern "C" void __cdecl free(void* pMemory);   // 0x00000001414E8158
extern "C" void* __cdecl calloc(size_t nCount, size_t nSize);   // 0x00000001414F9E9C
// iblis: differs the thunk's real arguments, _recalloc's
void* sub_0000000141507570(void* pMemory, size_t nCount, size_t nSize);   // 0x0000000141507570
[[noreturn]] void sub_00000001412A5740(long hr);   // 0x00000001412A5740
[[noreturn]] void sub_0000000141475FF0();   // 0x0000000141475FF0
void sub_0000000141478AD0(void* pArg1, void* pArg2, int nArg3);   // 0x0000000141478AD0
extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr,
    int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);
extern "C" __declspec(dllimport) int __stdcall WideCharToMultiByte(unsigned int CodePage, unsigned long dwFlags, const wchar_t* lpWideCharStr,
    int cchWideChar, char* lpMultiByteStr, int cbMultiByte, const char* lpDefaultChar, int* lpUsedDefaultChar);
extern "C" __declspec(dllimport) unsigned long __stdcall GetLastError();
__declspec(noinline) __declspec(noreturn) static void AtlThrow(long hr) { sub_00000001412A5740(hr); }

#define ATLENSURE_THROW(e, hr) if (!(e)) AtlThrow(hr)
__forceinline void DroppedBuffer(int n) { char aBuffer[16]; aBuffer[n & 15] = 0; }
// ATL's atlconv.h.
template <class T>
__forceinline void AtlConvAllocMemory(T** ppBuff, int nLength, T* pszFixedBuffer, int nFixedBufferLength)
{
    
    ATLENSURE_THROW(ppBuff != nullptr, 0x80070057L);
    ATLENSURE_THROW(nLength >= 0, 0x80070057L);
    ATLENSURE_THROW(pszFixedBuffer != nullptr, 0x80070057L);
    if (*ppBuff != pszFixedBuffer)
    {
        T* p;
        if (nLength > nFixedBufferLength)
        {
            T* ppReallocBuf = static_cast<T*>(sub_0000000141507570(*ppBuff, nLength, sizeof(T)));
            if (ppReallocBuf == nullptr)
                AtlThrow(0x8007000EL);
            *ppBuff = ppReallocBuf;
        }
        else
        {
            free(*ppBuff);
            *ppBuff = pszFixedBuffer;
        }
    }
    else
    {
        if (nLength > nFixedBufferLength)
            *ppBuff = static_cast<T*>(calloc(nLength, sizeof(T)));
        else
            *ppBuff = pszFixedBuffer;
    }
    if (*ppBuff != nullptr)
        return;
    AtlThrow(0x8007000EL);
}
struct CA2WEX
{
    wchar_t* m_psz;                             // 0x00
    wchar_t m_szBuffer[260];                    // 0x08

    void Init(const char* psz);
};
struct CW2AEX
{
    char* m_psz;                                // 0x00
    char m_szBuffer[260];                       // 0x08

    void Init(const wchar_t* psz);
};
// 0x0000000141478670
void CA2WEX::Init(const char* psz)
{
    if (psz == nullptr)
    {
        m_psz = nullptr;
        return;
    }
    
    const int nLengthA = static_cast<int>(strlen(psz)) + 1;
    int nLengthW = nLengthA;
    AtlConvAllocMemory(&m_psz, nLengthW, m_szBuffer, 260);
    int bFailed = 0 == MultiByteToWideChar(65001, 0, psz, nLengthA, m_psz, nLengthW);
    if (bFailed)
    {
        if (GetLastError() == 122)
        {
            nLengthW = MultiByteToWideChar(65001, 0, psz, nLengthA, nullptr, 0);
            AtlConvAllocMemory(&m_psz, nLengthW, m_szBuffer, 260);
            bFailed = 0 == MultiByteToWideChar(65001, 0, psz, nLengthA, m_psz, nLengthW);
        }
    }
    if (bFailed)
    {
        sub_0000000141478AD0(m_psz, m_szBuffer, 260);
        sub_0000000141475FF0();
    }
}
