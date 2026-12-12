extern "C" __declspec(dllimport) int __stdcall UnnamedImport_1415DCAF8(void* hHandle);

struct D2UnknownStrc
{
    char unk0x00[0x18];
    void* h18;                              // 0x18
};

// 0x0000000140B28CC0
bool sub_0000000140B28CC0(D2UnknownStrc* pThis)
{
    return UnnamedImport_1415DCAF8(pThis->h18) != 0;
}
