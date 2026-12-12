struct SmallVec { void* data; unsigned __int64 size; unsigned __int64 cap; char inl[7 * 8]; };

// 0x00000001403CE3A0
SmallVec* sub_00000001403CE3A0(SmallVec* v)
{
    v->size = 0;
    v->data = v->inl;
    v->cap = 0x8000000000000000ull | 7;
    return v;
}
