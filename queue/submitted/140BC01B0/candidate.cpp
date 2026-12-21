// iblis: eh:a
// A C++/WinRT ABI entry: run the call, and turn any exception into an HRESULT (winrt::to_hresult).

struct hresult_140BBF140
{
    hresult_140BBF140(int nValue) noexcept : value(nValue) {}
    int value;
};

hresult_140BBF140 sub_0000000140BBF140();   // 0x0000000140BBF140
void sub_0000000140BBF8D0();   // 0x0000000140BBF8D0

// 0x0000000140BC01B0
int sub_0000000140BC01B0(void* pThis, void* pArg1, void* pArg2)
{
    try
    {
        sub_0000000140BBF8D0();
        return 0;
    }
    catch (...)
    {
        return sub_0000000140BBF140().value;
    }
}
