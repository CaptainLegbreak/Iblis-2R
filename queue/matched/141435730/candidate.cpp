
typedef void (*FreeFn140AF0C60)(void*,void*);
extern FreeFn140AF0C60 g_0000000141F68458; // 0x0000000141F68458
extern void* g_0000000141F68450; // 0x0000000141F68450
extern const char g_00000001416EC0E8[]; // 0x00000001416EC0E8
void sub_000000014157AA04(void*); // 0x000000014157AA04
// iblis: differs frees its pointer, as the verified free helper declares; starter void() declarations omit the argument.
struct Block_141435730{void* pMemory;unsigned long long nSize;void (*pDestroy)(Block_141435730*);};
inline void FreeBlock_141435730(void* p){if(p&&p!=g_00000001416EC0E8){if(g_0000000141F68458)g_0000000141F68458(g_0000000141F68450,p);else sub_000000014157AA04(p);}}
// 0x0000000141435730
void sub_0000000141435730(Block_141435730* p){if(p){if(p->pDestroy){FreeBlock_141435730(p->pMemory);p->pDestroy(p);}else FreeBlock_141435730(p);}}
