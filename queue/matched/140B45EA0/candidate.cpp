// iblis: eh:a
// A C++/WinRT ABI entry: run the call, and turn any exception into an HRESULT (winrt::to_hresult).

struct hresult_140B44E30
{
    hresult_140B44E30(int nValue) noexcept : value(nValue) {}
    int value;
};

hresult_140B44E30 sub_0000000140B44E30();   // 0x0000000140B44E30
void sub_0000000140B455C0();   // 0x0000000140B455C0

// 0x0000000140B45EA0
int sub_0000000140B45EA0(void* pThis, void* pArg1, void* pArg2)
{
    try
    {
        sub_0000000140B455C0();
        return 0;
    }
    catch (...)
    {
        return sub_0000000140B44E30().value;
    }
}
