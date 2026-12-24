typedef void (*FreeFn140A76ED0)(void*,void*);
extern FreeFn140A76ED0 g_0000000141E791E8; // 0x0000000141E791E8
extern void* g_0000000141E791E0; // 0x0000000141E791E0
void sub_00000001414E8158(void*); // 0x00000001414E8158
// iblis: differs frees its pointer, as the verified free helper declares; starter void() declarations omit the argument.
struct Block_1413A6900{void* pMemory;unsigned long long nSize;void (*pDestroy)(Block_1413A6900*);};
inline void FreeBlock_1413A6900(void* p){if(p&&p!=""){if(g_0000000141E791E8)g_0000000141E791E8(g_0000000141E791E0,p);else sub_00000001414E8158(p);}}
// 0x00000001413A6900
void sub_00000001413A6900(Block_1413A6900* p){if(p){if(p->pDestroy){FreeBlock_1413A6900(p->pMemory);p->pDestroy(p);}else FreeBlock_1413A6900(p);}}
