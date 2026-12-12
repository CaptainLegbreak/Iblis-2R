struct SmallVec { void* data; unsigned __int64 size; unsigned __int64 cap; char inl[5 * 8]; };

// 0x000000014024FC30
SmallVec* sub_000000014024FC30(SmallVec* v)
{
    v->size = 0;
    v->data = v->inl;
    v->cap = 0x8000000000000000ull | 5;
    return v;
}
