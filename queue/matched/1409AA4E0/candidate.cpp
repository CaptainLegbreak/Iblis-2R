struct S { __int64 q[12]; };

// 0x00000001409AA4E0
S* sub_00000001409AA4E0(void* unused, S* s)
{
    *s = S();
    return s;
}
