// Written by port/gen2.py from the disassembly.

struct Event14108AF40;
struct Bound_14108AF40;
Event14108AF40* sub_000000014108AF40(Event14108AF40* pEvent, const Bound_14108AF40* pSource);   // 0x000000014108AF40

// 0x0000000141089A30
void sub_0000000141089A30(char* pThis, void* pOther)
{
    sub_000000014108AF40((Event14108AF40*)pOther, (const Bound_14108AF40*)(pThis + 8));
}
