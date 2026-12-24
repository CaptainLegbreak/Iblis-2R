// iblis: eh:sc
int* _errno();
void _invalid_parameter_noinfo();
void sub_00000001414F81D0(void*);   // 0x00000001414F81D0
void sub_00000001414F81DC(void*);   // 0x00000001414F81DC
int _ungetc_nolock(int, void*);
// 0x0000000141509338
int ungetc(int c, void* file)
{
    if (!file) {
        *_errno() = 0x16;
        _invalid_parameter_noinfo();
        return -1;
    }
    sub_00000001414F81D0(file);
    int result;
    __try {
        result = _ungetc_nolock(c, file);
    }
    __finally {
        sub_00000001414F81DC(file);
    }
    return result;
}
