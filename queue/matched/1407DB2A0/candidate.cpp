struct Obj_1407DB2A0 { void* vtbl; int* pCount; };

// 0x00000001407DB2A0
void sub_00000001407DB2A0(Obj_1407DB2A0* pThis, const unsigned int** ppTag)
{
    if (**ppTag == 0x444D4853)
        ++*pThis->pCount;
}
