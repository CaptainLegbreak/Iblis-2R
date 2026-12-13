// Stands for the STL constructor std::bad_alloc::bad_alloc(): sets the what() text and the
// class vftable (0x141754160); /EH is off under the fixed flags, so the object is spelled out as a plain struct.
struct D2UnknownExceptionStrc
{
    const void* pVftable;                   // 0x00
    const char* szWhat;                     // 0x08
};

extern const char g_0000000141754160[];   // 0x0000000141754160

// 0x0000000140BBEC20
D2UnknownExceptionStrc* sub_0000000140BBEC20(D2UnknownExceptionStrc* pThis)
{
    pThis->szWhat = "bad allocation";
    pThis->pVftable = g_0000000141754160;
    return pThis;
}
