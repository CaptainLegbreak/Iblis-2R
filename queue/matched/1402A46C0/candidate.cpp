extern "C" void* memcpy(void* d, const void* s, unsigned long long n);
struct Buffer { void* p0; void* pData; int nSize; };
struct Src { void* p0; void* pData; int nSize; };
struct Obj { void* p0; unsigned char nSlot; };
extern char g_0000000141D26310[120];   // 0x0000000141D26310
struct Text_1400CCA10;
void sub_00000001400CCA10(Text_1400CCA10* pText, unsigned int nSize);   // 0x00000001400CCA10

// 0x00000001402A46C0
void sub_00000001402A46C0(const Obj* o, Src** ps, const int* pType)
{
    if (*pType != 3)
        return;
    Buffer* b = (Buffer*)g_0000000141D26310 + o->nSlot;
    b->nSize = 0;
    sub_00000001400CCA10((Text_1400CCA10*)b, (*ps)->nSize);
    memcpy(b->pData, (*ps)->pData, (unsigned)b->nSize);
}
