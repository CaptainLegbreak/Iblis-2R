// Shows a UTF-8 message box: converts the text and caption to UTF-16, picks the icon from the severity
// (0 information, 1 warning, otherwise error) and maps the button pressed to 0 (OK or Yes), 1 (No) or 2.
#include <string.h>

struct HWND__;
typedef HWND__* HWND;

extern "C" __declspec(dllimport) int __stdcall MultiByteToWideChar(unsigned int CodePage, unsigned long dwFlags, const char* lpMultiByteStr,
    int cbMultiByte, wchar_t* lpWideCharStr, int cchWideChar);
extern "C" __declspec(dllimport) int __stdcall MessageBoxW(HWND hWnd, const wchar_t* lpText, const wchar_t* lpCaption, unsigned int uType);

struct IAllocator_415AEB00
{
    virtual void Slot0();
    virtual void* Allocate(unsigned long long nSize, unsigned long long nAlignment);
    virtual void Slot2();
    virtual void Slot3();
    virtual void Free(void* pMemory);
};
IAllocator_415AEB00* sub_0000000140BB4BD0(); // 0x0000000140BB4BD0

struct Array { unsigned short* data; unsigned long long size; unsigned long long capacity:63; unsigned long long notOwned:1; };
void sub_0000000140BB4FB0(Array* self, unsigned long long size); // 0x0000000140BB4FB0

struct WideText_140BB4C90
{
    Array tArray;
    unsigned short aBuffer[0x80];

    WideText_140BB4C90()
    {
        tArray.capacity = 0x80;
        tArray.notOwned = 1;
        tArray.data = aBuffer;
        aBuffer[0] = 0;
        tArray.size = 1;
    }
    ~WideText_140BB4C90()
    {
        if (!tArray.notOwned)
        {
            unsigned short* pOld = tArray.data;
            sub_0000000140BB4BD0()->Free(pOld);
            tArray.data = nullptr;
        }
    }
    void Assign(const char* szText)
    {
        if (szText)
        {
            int nLength = MultiByteToWideChar(0xFDE9, 0, szText, -1, nullptr, 0);
            if (nLength)
            {
                sub_0000000140BB4FB0(&tArray, nLength);
                MultiByteToWideChar(0xFDE9, 0, szText, -1, (wchar_t*)tArray.data, nLength);
            }
        }
    }
};

struct Window_140BB4C90
{
    HWND Handle() { return (HWND)this; }
};

// 0x0000000140BB4C90
int sub_0000000140BB4C90(struct Window_140BB4C90* pWindow, void* pUnused, int nSeverity, const char* szText, const char* szCaption)
{
    WideText_140BB4C90 tCaption;
    tCaption.Assign(szCaption);
    WideText_140BB4C90 tText;
    tText.Assign(szText);
    unsigned int nType;
    switch ((unsigned)nSeverity)
    {
    case 0:
        nType = 0x40;
        break;
    case 1:
        nType = 0x30;
        break;
    case 2:
        nType = 0x10;
        break;
    default:
        nType = 0x10;
        break;
    }
    int nResult;
    switch (MessageBoxW(pWindow ? pWindow->Handle() : nullptr, (wchar_t*)tText.tArray.data, (wchar_t*)tCaption.tArray.data, nType))
    {
    case 1:
    case 6:
        nResult = 0;
        break;
    case 7:
        nResult = 1;
        break;
    default:
        nResult = 2;
        break;
    }
    return nResult;
}
