// iblis: eh:sc
int* _errno();
void _invalid_parameter_noinfo();
void sub_00000001415868F0(void*);   // 0x00000001415868F0
void sub_00000001415868FC(void*);   // 0x00000001415868FC
int _ungetc_nolock(int, void*);
// 0x0000000141598B78
int ungetc(int c, void* file)
{
    if (!file) {
        *_errno() = 0x16;
        _invalid_parameter_noinfo();
        return -1;
    }
    sub_00000001415868F0(file);
    int result;
    __try {
        result = _ungetc_nolock(c, file);
    }
    __finally {
        sub_00000001415868FC(file);
    }
    return result;
}
