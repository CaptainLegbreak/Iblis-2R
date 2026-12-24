struct SmallVec { void* data; unsigned __int64 size; unsigned __int64 cap; char inl[7 * 8]; };

// 0x0000000140382760
SmallVec* sub_0000000140382760(SmallVec* v)
{
    v->size = 0;
    v->data = v->inl;
    v->cap = 0x8000000000000000ull | 7;
    return v;
}
