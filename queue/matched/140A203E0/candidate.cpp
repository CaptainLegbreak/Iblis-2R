struct Object_140A5FBF0;
void sub_0000000140A5FBF0(Object_140A5FBF0*); // 0x0000000140A5FBF0
extern "C" __declspec(dllimport) int FreeLibrary(void*);
extern const char g_0000000141766238[]; // 0x0000000141766238
extern const char g_00000001417320E0[]; // 0x00000001417320E0
struct Node_140A2CE50;struct Node_140A2CDB0;
struct Tree_140A2CE50
{
Node_140A2CE50* pRoot;
char unk8[0x20];
// non-original: redundant qualification keeps the two verified Erase markers distinct.
void Tree_140A2CE50::Erase(Node_140A2CE50*); // 0x0000000140A2CE50
};
struct Tree_140A2CDB0
{
Node_140A2CDB0* pRoot;
char unk8[0x20];
// non-original: redundant qualification keeps the two verified Erase markers distinct.
void Tree_140A2CDB0::Erase(Node_140A2CDB0*); // 0x0000000140A2CDB0
};
struct TreeNode;struct Tree{TreeNode* pRoot;};
void sub_00000001401046B0(Tree*); // 0x00000001401046B0
struct Tree_140A2CD10{void* pRoot;char unk8[0x20];};
struct Node_140A2CD10;
void sub_0000000140A2CD10(void* pTree,Node_140A2CD10* pNode);   // 0x0000000140A2CD10
struct Base_140A203E0{const void* pVtbl;char unk8[0x18];~Base_140A203E0(){pVtbl=g_00000001417320E0;}};
struct Object_140A203E0{const void* pVtbl;char unk8[0xC0];Tree_140A2CDB0 tC8;Tree tF0;char unkF8[0x20];Tree_140A2CD10 t118;Base_140A203E0 t140,t160,t180;char unk1A0[0x10];Tree_140A2CE50 t1B0;void* hModule;};
// 0x0000000140A203E0
void sub_0000000140A203E0(Object_140A203E0* pThis){pThis->pVtbl=g_0000000141766238;sub_0000000140A5FBF0((Object_140A5FBF0*)pThis);if(pThis->hModule)FreeLibrary(pThis->hModule);pThis->hModule=nullptr;pThis->t1B0.Erase(pThis->t1B0.pRoot);pThis->t180.~Base_140A203E0();pThis->t160.~Base_140A203E0();pThis->t140.~Base_140A203E0();sub_0000000140A2CD10((void*)&pThis->t118, (Node_140A2CD10*)pThis->t118.pRoot);sub_00000001401046B0(&pThis->tF0);pThis->tC8.Erase(pThis->tC8.pRoot);pThis->pVtbl=g_00000001417320E0;}




