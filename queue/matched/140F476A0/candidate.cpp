struct Store_140F46D30{char aUnknown00[0x30];char aItems[0x10];};
extern Store_140F46D30 g_0000000141FA2680; // 0x0000000141FA2680
struct Handler_140F476A0;
struct VTable_140F476A0{void* slots[0x58/8];bool(*Handle)(Handler_140F476A0*,const Store_140F46D30&,void*,void*,void*);};
struct Handler_140F476A0{VTable_140F476A0* pVtbl;};
struct Owner_140F476A0{char unk0[0x18];Handler_140F476A0* pHandler;Store_140F46D30* pStore;};
// 0x0000000140F476A0
bool sub_0000000140F476A0(Owner_140F476A0* pThis,void* pArg1,void* pArg2,void* pArg3){auto pHandler=pThis->pHandler;if(!pHandler)return false;Store_140F46D30 store=pThis->pStore?*pThis->pStore:g_0000000141FA2680;return pHandler->pVtbl->Handle(pHandler,store,pArg3,pArg1,pArg2);}
