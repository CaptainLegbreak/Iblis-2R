struct Arguments_0000000140FD3CB0 { void* pFirst; char pad8[8]; void* pSecond; char pad18[8]; void* pThird; char pad28[8]; void* pFourth; char pad38[8]; void* pFifth; char pad48[8]; void* pSixth; char pad58[8]; void* pSeventh; };
typedef void (*Function_0000000140FD3CB0)(void*, void*, void*, void*, void*, void*, void*);

// 0x0000000140FD3CB0
void sub_0000000140FD3CB0(const Arguments_0000000140FD3CB0* pArguments, void* pUnused, Function_0000000140FD3CB0 pfnCall)
{
    pfnCall(pArguments->pFirst, pArguments->pSecond, pArguments->pThird, pArguments->pFourth, pArguments->pFifth, pArguments->pSixth, pArguments->pSeventh);
}
