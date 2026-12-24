struct Obj { void* v; char* p; };
void Broadcast(char* pThis, void* p2, void* p3, void* p4);   // 0x0000000141068270

// 0x000000014109DF50
void sub_000000014109DF50(Obj* o, int* q, void* p3, void* p4)
{
    if (*q == 0)
        Broadcast(o->p + 0x1E0, o->p + 0x28, p3, p4);
}
