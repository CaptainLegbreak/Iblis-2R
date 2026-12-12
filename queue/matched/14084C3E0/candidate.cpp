struct Obj_14084C3E0 { void* vtbl; int* pCount; };

// 0x000000014084C3E0
void sub_000000014084C3E0(Obj_14084C3E0* pThis, const unsigned int** ppTag)
{
    if (**ppTag == 0x444D4853)
        ++*pThis->pCount;
}
