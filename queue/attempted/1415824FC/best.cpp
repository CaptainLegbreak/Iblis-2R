// iblis: eh:sc
int* _errno();
void _invalid_parameter_noinfo();
void sub_00000001415868F0(void*);   // 0x00000001415868F0
void sub_00000001415868FC(void*);   // 0x00000001415868FC
long common_ftell_nolock(void*);
// 0x00000001415824FC
long common_ftell(void* file)
{
    if (!file) {
        *_errno() = 0x16;
        _invalid_parameter_noinfo();
        return -1;
    }
    sub_00000001415868F0(file);
    long result;
    __try {
        result = common_ftell_nolock(file);
    }
    __finally {
        sub_00000001415868FC(file);
    }
    return result;
}
