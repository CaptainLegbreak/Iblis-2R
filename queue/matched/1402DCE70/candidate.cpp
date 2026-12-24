struct Buf { char pad[0x20]; char* begin; char* end; char pad2[8]; char* out; unsigned __int64 len; };

// 0x00000001402DCE70
int sub_00000001402DCE70(Buf* b)
{
    unsigned __int64 n = b->end - b->begin;
    if (n > b->len) {
        b->out[n] = 0;
        b->len = n;
    }
    return 0;
}
