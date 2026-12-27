// iblis: eh:a
// A C++/WinRT ABI entry whose implementation is empty: it only answers success. The call still runs guarded, so that any
// exception becomes an HRESULT (winrt::to_hresult).

struct hresult_140B44E30
{
    hresult_140B44E30(int nValue) noexcept : value(nValue) {}
    int value;
};

hresult_140B44E30 sub_0000000140B44E30();   // 0x0000000140B44E30

struct Implementation_140B46050
{
    void Method() {}
};

// 0x0000000140B46050
int sub_0000000140B46050(Implementation_140B46050* pThis, void* pArg1, void* pArg2)
{
    try
    {
        pThis->Method();
        return 0;
    }
    catch (...)
    {
        return sub_0000000140B44E30().value;
    }
}
