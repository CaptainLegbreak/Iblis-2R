// Written by port/gen2.py from the disassembly.

struct Event1410EADB0;
struct Bound_1410EADB0;
Event1410EADB0* sub_00000001410EADB0(Event1410EADB0* pEvent, const Bound_1410EADB0* pSource);   // 0x00000001410EADB0

// 0x00000001410EAB60
void sub_00000001410EAB60(char* pThis, void* pOther)
{
    sub_00000001410EADB0((Event1410EADB0*)pOther, (const Bound_1410EADB0*)(pThis + 8));
}
