struct Object_140AC6E00
{
    virtual void Slot0(int nArg);
};

typedef void (*Callback_140AC6E00)(void* pContext, Object_140AC6E00* pObject, void* pArg1, void* pArg2, bool bFlag, void* pArg3, int nArg4);

struct Hooks_140AC6E00
{
    char _pad00[0x08];
    Callback_140AC6E00 pfnNotify;   // 0x08
    void* pContext;                 // 0x10
};

Hooks_140AC6E00* sub_0000000140AB60C0();   // 0x0000000140AB60C0

extern "C" __declspec(dllimport) int CloseHandle(void*);
struct Object_140ADD400{char unk0[0x10];void* hFile;char unk18[0x30];Object_140AC6E00* p48;char unk50[8];Object_140AC6E00* p58;};
inline void Release_140ADD400(Object_140AC6E00*& r){auto p=r;if(p){auto h=sub_0000000140AB60C0();h->pfnNotify(h->pContext,p,nullptr,nullptr,true,nullptr,0);r=nullptr;}}
// 0x0000000140ADD400
void sub_0000000140ADD400(Object_140ADD400* pThis){if(pThis->hFile!=(void*)-1){CloseHandle(pThis->hFile);pThis->hFile=(void*)-1;}Release_140ADD400(pThis->p48);Release_140ADD400(pThis->p58);}
