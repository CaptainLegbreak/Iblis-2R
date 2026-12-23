// Written by port/gen2.py from the disassembly.

struct Event14110F390;
struct Bound_14110F390;
Event14110F390* sub_000000014110F390(Event14110F390* pEvent, const Bound_14110F390* pSource);   // 0x000000014110F390

// 0x000000014110DD10
void sub_000000014110DD10(char* pThis, void* pOther)
{
    sub_000000014110F390((Event14110F390*)pOther, (const Bound_14110F390*)(pThis + 8));
}
