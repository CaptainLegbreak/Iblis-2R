extern "C" __declspec(dllimport) int __stdcall UnnamedImport_1415DCAF8(void* hHandle);

struct D2UnknownStrc
{
    char unk0x00[0x38];
    void* h38;                              // 0x38
};

// 0x0000000140804830
bool sub_0000000140804830(D2UnknownStrc* pThis)
{
    return UnnamedImport_1415DCAF8(pThis->h38) != 0;
}
