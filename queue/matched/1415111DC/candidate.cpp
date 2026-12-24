extern int _raise_exc_ex(void*, void*, void*, void*, void*, void*, int); // 0x0000000141510ECC
// 0x00000001415111DC
int _raise_excf(void* a, void* b, void* c, void* d, void* e, void* f)
{
    return _raise_exc_ex(a, b, c, d, e, f, 1);
}
