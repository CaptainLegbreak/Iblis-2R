// iblis: eh:sc
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void* hObject) noexcept(false);


// An owned file handle; -1 when empty.
struct UniqueHandle_140AAF7D0
{
    void* hHandle;

    UniqueHandle_140AAF7D0() : hHandle((void*)-1) {}
    UniqueHandle_140AAF7D0(UniqueHandle_140AAF7D0&& tOther) : hHandle(tOther.hHandle)
    {
        tOther.hHandle = (void*)-1;
    }
    ~UniqueHandle_140AAF7D0() noexcept(false)
    {
        if (hHandle != (void*)-1)
        {
            CloseHandle(hHandle);
            hHandle = (void*)-1;
        }
    }
    void* Release()
    {
        void* hOld = hHandle;
        hHandle = (void*)-1;
        return hOld;
    }
    UniqueHandle_140AAF7D0& operator=(UniqueHandle_140AAF7D0&& tOther)
    {
        if (hHandle != (void*)-1)
        {
            CloseHandle(hHandle);
            hHandle = (void*)-1;
        }
        hHandle = tOther.Release();
        return *this;
    }
};

struct Span_140AAF7D0
{
    const void* pData;
    unsigned long long nSize;

    Span_140AAF7D0(const Span_140AAF7D0& tOther) : pData(tOther.pData), nSize(tOther.nSize) {}
};

struct Base_140AAF2F0
{
    virtual void Slot0();
    char pad08[0x138 - 0x08];

    // 0x0000000140AAF2F0
    Base_140AAF2F0(Span_140AAF7D0 tName, void* pArg);
    ~Base_140AAF2F0();              // 0x0000000140AAF430
};

struct RawHandle_140AAF7D0
{
    void* hHandle;

    RawHandle_140AAF7D0() : hHandle((void*)-1) {}
    RawHandle_140AAF7D0& operator=(UniqueHandle_140AAF7D0&& tOther)
    {
        hHandle = tOther.Release();
        return *this;
    }
};

struct File_140AAF7D0 : Base_140AAF2F0
{
    UniqueHandle_140AAF7D0 hFile;   // 0x138
    unsigned long long nPosition;   // 0x140

    void Slot0() override;          // 0x0000000140AAF860
    File_140AAF7D0(UniqueHandle_140AAF7D0 hHandle, Span_140AAF7D0 tName, void* pArg);
};

// 0x0000000140AAF7D0
File_140AAF7D0::File_140AAF7D0(UniqueHandle_140AAF7D0 hHandle, Span_140AAF7D0 tName, void* pArg)
    : Base_140AAF2F0(tName, pArg), nPosition(0)
{
    hFile = static_cast<UniqueHandle_140AAF7D0&&>(hHandle);
}
