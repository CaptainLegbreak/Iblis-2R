extern "C" void* memcpy(void* d, const void* s, unsigned long long n);
struct Buffer { void* p0; void* pData; int nSize; };
struct Src { void* p0; void* pData; int nSize; };
struct Obj { void* p0; unsigned char nSlot; };
extern char g_0000000141E15590[120];   // 0x0000000141E15590
struct Text_1400E4020;
void sub_00000001400E4020(Text_1400E4020* pText, unsigned int nSize);   // 0x00000001400E4020

// 0x00000001402EC4D0
void sub_00000001402EC4D0(const Obj* o, Src** ps, const int* pType)
{
    if (*pType != 3)
        return;
    Buffer* b = (Buffer*)g_0000000141E15590 + o->nSlot;
    b->nSize = 0;
    sub_00000001400E4020((Text_1400E4020*)b, (*ps)->nSize);
    memcpy(b->pData, (*ps)->pData, (unsigned)b->nSize);
}
