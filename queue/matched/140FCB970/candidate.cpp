struct Store_140FCB000{char aUnknown00[0x30];char aItems[0x10];};
extern Store_140FCB000 g_0000000142091C90; // 0x0000000142091C90
struct Handler_140FCB970;
struct VTable_140FCB970{void* slots[0x58/8];bool(*Handle)(Handler_140FCB970*,const Store_140FCB000&,void*,void*,void*);};
struct Handler_140FCB970{VTable_140FCB970* pVtbl;};
struct Owner_140FCB970{char unk0[0x18];Handler_140FCB970* pHandler;Store_140FCB000* pStore;};
// 0x0000000140FCB970
bool sub_0000000140FCB970(Owner_140FCB970* pThis,void* pArg1,void* pArg2,void* pArg3){auto pHandler=pThis->pHandler;if(!pHandler)return false;Store_140FCB000 store=pThis->pStore?*pThis->pStore:g_0000000142091C90;return pHandler->pVtbl->Handle(pHandler,store,pArg3,pArg1,pArg2);}
