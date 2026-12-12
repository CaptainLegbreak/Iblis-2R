struct Buf { char pad[0x20]; wchar_t* begin; wchar_t* end; char pad2[8]; wchar_t* out; unsigned __int64 len; };

// 0x000000014143EA30
int sub_000000014143EA30(Buf* b)
{
    unsigned __int64 n = b->end - b->begin;
    if (n > b->len) {
        b->out[n] = 0;
        b->len = n;
    }
    return 0;
}
