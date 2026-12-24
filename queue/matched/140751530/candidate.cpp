// Stands for the STL constructor std::bad_array_new_length::bad_array_new_length(): sets the what() text and the
// class vftable (0x141667370); /EH is off under the fixed flags, so the object is spelled out as a plain struct.
struct D2UnknownExceptionStrc
{
    const void* pVftable;                   // 0x00
    const char* szWhat;                     // 0x08
};

extern const char g_0000000141667370[];   // 0x0000000141667370

// 0x0000000140751530
D2UnknownExceptionStrc* sub_0000000140751530(D2UnknownExceptionStrc* pThis)
{
    pThis->szWhat = "bad array new length";
    pThis->pVftable = g_0000000141667370;
    return pThis;
}
