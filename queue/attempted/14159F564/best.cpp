extern int _raise_exc_ex(void*, void*, void*, void*, void*, void*, char); // 0x000000014159F58C
// 0x000000014159F564
int _raise_exc(void* a, void* b, void* c, void* d, void* e, void* f)
{
    return _raise_exc_ex(a, b, c, d, e, f, 0);
}
