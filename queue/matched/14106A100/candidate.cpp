// Written by port/gen2.py from the disassembly.

struct Callable_14106A410;
struct Bound_14106A410;
Callable_14106A410* sub_000000014106A410(Callable_14106A410* pThis, const Bound_14106A410* pFrom);   // 0x000000014106A410

// 0x000000014106A100
void sub_000000014106A100(char* pThis, void* pOther)
{
    sub_000000014106A410((Callable_14106A410*)pOther, (const Bound_14106A410*)(pThis + 8));
}
