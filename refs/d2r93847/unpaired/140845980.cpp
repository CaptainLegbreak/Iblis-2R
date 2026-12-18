// Constructor: zeroes the three pointers and registers with the UI system 0x143440170 when it exists (0x1408459C0).
// Written from the disassembly as a plain function.

struct D2Global143440170Strc;

struct sub_0000000140845980_Object
{
    void* p00;                                       // +0x00
    void* p08;                                       // +0x08
    void* p10;                                       // +0x10
};

extern D2Global143440170Strc* g_0000000143440170;   // 0x0000000143440170
void sub_00000001408459C0(D2Global143440170Strc* pSystem, sub_0000000140845980_Object* pObject);   // 0x00000001408459C0

// 0x0000000140845980
sub_0000000140845980_Object* sub_0000000140845980(sub_0000000140845980_Object* pObject)
{
    pObject->p00 = nullptr;
    pObject->p08 = nullptr;
    pObject->p10 = nullptr;
    if (g_0000000143440170)
        sub_00000001408459C0(g_0000000143440170, pObject);
    return pObject;
}
