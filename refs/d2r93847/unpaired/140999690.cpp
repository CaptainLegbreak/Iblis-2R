// Runs 0x140999350 with the constant table at 0x141E9B790 and a copy of the 16-byte value.

struct sub_0000000140999690_Value
{
    long long nFirst;                                // +0x00
    long long nSecond;                               // +0x08
};

void sub_0000000140999350(void* pObject, const void* pTable, sub_0000000140999690_Value tValue);   // 0x0000000140999350
extern const char g_0000000141E9B790[];   // 0x0000000141E9B790

// 0x0000000140999690
void sub_0000000140999690(void* pObject, const sub_0000000140999690_Value* pValue)
{
    sub_0000000140999350(pObject, g_0000000141E9B790, *pValue);
}
