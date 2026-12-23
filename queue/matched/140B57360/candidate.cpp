struct Object_140B40DC0
{
    virtual void Slot0(int nArg);
};

typedef void (*Callback_140B40DC0)(void* pContext, Object_140B40DC0* pObject, void* pArg1, void* pArg2, bool bFlag, void* pArg3, int nArg4);

struct Adapter_140B2F0D0
{
    char _pad00[0x08];
    Callback_140B40DC0 pfnNotify;   // 0x08
    void* pContext;                 // 0x10
};

Adapter_140B2F0D0* sub_0000000140B2F0D0();   // 0x0000000140B2F0D0

extern "C" __declspec(dllimport) int CloseHandle(void*);
struct Object_140B57360{char unk0[0x10];void* hFile;char unk18[0x30];Object_140B40DC0* p48;char unk50[8];Object_140B40DC0* p58;};
inline void Release_140B57360(Object_140B40DC0*& r){auto p=r;if(p){auto h=sub_0000000140B2F0D0();h->pfnNotify(h->pContext,p,nullptr,nullptr,true,nullptr,0);r=nullptr;}}
// 0x0000000140B57360
void sub_0000000140B57360(Object_140B57360* pThis){if(pThis->hFile!=(void*)-1){CloseHandle(pThis->hFile);pThis->hFile=(void*)-1;}Release_140B57360(pThis->p48);Release_140B57360(pThis->p58);}
