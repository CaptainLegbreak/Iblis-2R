struct Object_1409ECEB0;
void sub_00000001409ECEB0(Object_1409ECEB0*); // 0x00000001409ECEB0
extern "C" __declspec(dllimport) int FreeLibrary(void*);
extern const char g_0000000141678E30[]; // 0x0000000141678E30
extern const char g_0000000141645A60[]; // 0x0000000141645A60
struct Node_1409BA240;struct Node_1409BA1A0;
struct Tree_1409BA240
{
Node_1409BA240* pRoot;
char unk8[0x20];
// non-original: redundant qualification keeps the two verified Erase markers distinct.
void Tree_1409BA240::Erase(Node_1409BA240*); // 0x00000001409BA240
};
struct Tree_1409BA1A0
{
Node_1409BA1A0* pRoot;
char unk8[0x20];
// non-original: redundant qualification keeps the two verified Erase markers distinct.
void Tree_1409BA1A0::Erase(Node_1409BA1A0*); // 0x00000001409BA1A0
};
struct TreeNode;struct Tree{TreeNode* pRoot;};
void sub_00000001400E8000(Tree*); // 0x00000001400E8000
struct Tree_1409BA100{void* pRoot;char unk8[0x20];};
struct Node_1409BA100;
void sub_00000001409BA100(void* pTree,Node_1409BA100* pNode);   // 0x00000001409BA100
struct Base_1409AD7D0{const void* pVtbl;char unk8[0x18];~Base_1409AD7D0(){pVtbl=g_0000000141645A60;}};
struct Object_1409AD7D0{const void* pVtbl;char unk8[0xC0];Tree_1409BA1A0 tC8;Tree tF0;char unkF8[0x20];Tree_1409BA100 t118;Base_1409AD7D0 t140,t160,t180;char unk1A0[0x10];Tree_1409BA240 t1B0;void* hModule;};
// 0x00000001409AD7D0
void sub_00000001409AD7D0(Object_1409AD7D0* pThis){pThis->pVtbl=g_0000000141678E30;sub_00000001409ECEB0((Object_1409ECEB0*)pThis);if(pThis->hModule)FreeLibrary(pThis->hModule);pThis->hModule=nullptr;pThis->t1B0.Erase(pThis->t1B0.pRoot);pThis->t180.~Base_1409AD7D0();pThis->t160.~Base_1409AD7D0();pThis->t140.~Base_1409AD7D0();sub_00000001409BA100((void*)&pThis->t118, (Node_1409BA100*)pThis->t118.pRoot);sub_00000001400E8000(&pThis->tF0);pThis->tC8.Erase(pThis->tC8.pRoot);pThis->pVtbl=g_0000000141645A60;}




