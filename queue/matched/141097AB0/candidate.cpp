// Written by port/gen2.py from the disassembly.

struct Event1410993C0;
struct Bound_1410993C0;
Event1410993C0* sub_00000001410993C0(Event1410993C0* pEvent, const Bound_1410993C0* pSource);   // 0x00000001410993C0

// 0x0000000141097AB0
void sub_0000000141097AB0(char* pThis, void* pOther)
{
    sub_00000001410993C0((Event1410993C0*)pOther, (const Bound_1410993C0*)(pThis + 8));
}
