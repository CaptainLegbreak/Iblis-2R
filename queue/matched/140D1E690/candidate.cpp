
unsigned long long sub_00000001400649B0(const char*,unsigned long long); // 0x00000001400649B0
// Real FNV entry step inlined from the verified recursive hash body.
inline unsigned long long Hash_140D1E690(const char* text){return *text?sub_00000001400649B0(text+1,(0xCBF29CE484222325ULL^static_cast<unsigned char>(*text))*0x100000001B3ULL):0xCBF29CE484222325ULL;}
struct Buffer_1406577E0{char unknown0[16];void* pData;};
void sub_00000001406577E0(Buffer_1406577E0*,const void*,unsigned long long); // 0x00000001406577E0
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct IAllocator_00000001415B6610;
extern IAllocator_00000001415B6610 g_0000000141A87F18;   // 0x0000000141A87F18
struct Message_140D1E690{unsigned long long type,event;void* pData;bool bFlag;~Message_140D1E690(){if(pData)reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141A87F18)->Free(pData);}};
struct UI;
struct UIVtbl_140D1E690{void* slots[4];void(*Send)(UI*,Message_140D1E690*);};
struct UI{UIVtbl_140D1E690* pVtbl;};
extern UI* g_0000000141EF6910; // 0x0000000141EF6910
// 0x0000000140D1E690
void sub_0000000140D1E690(void* pUnused,int nCount){auto event=Hash_140D1E690("UpdateNumCheckedItems");auto type=Hash_140D1E690("LootFilterRuleDetailsPanelMessage");Message_140D1E690 message;message.pData=nullptr;message.type=type;message.event=event;message.bFlag=false;sub_00000001406577E0(reinterpret_cast<Buffer_1406577E0*>(&message),&nCount,4);if(g_0000000141EF6910)g_0000000141EF6910->pVtbl->Send(g_0000000141EF6910,&message);}
