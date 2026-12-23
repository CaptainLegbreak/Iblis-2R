// The virtual copy of a callable: base vtable, the capture's copy constructor, derived vtable.
struct Array_140095460;
Array_140095460* sub_0000000140095460(Array_140095460* p,const Array_140095460* q);   // 0x0000000140095460
extern void* g_0000000141717548[];   // 0x0000000141717548
extern char g_0000000141761718[];   // 0x000000014171D708

// 0x00000001401718F0
void** sub_00000001401718F0(void** pThis, void** pWhere)
{
    pWhere[0] = g_0000000141717548;
    sub_0000000140095460((Array_140095460*)&pWhere[1], (const Array_140095460*)&pThis[1]);
    pWhere[0] = g_0000000141761718;
    return pWhere;
}
