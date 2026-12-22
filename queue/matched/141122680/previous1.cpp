struct Obj { void* v; char* p; };
void sub_00000001410EC550(char* pThis, void* p2, void* p3, void* p4);   // 0x00000001410EC550

// 0x0000000141122680
void sub_0000000141122680(Obj* o, int* q, void* p3, void* p4)
{
    if (*q == 0)
        sub_00000001410EC550(o->p + 0x1E0, o->p + 0x28, p3, p4);
}
