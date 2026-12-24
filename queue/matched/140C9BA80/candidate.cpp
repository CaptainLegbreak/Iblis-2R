
unsigned long long sub_000000014005FAB0(const char*,unsigned long long); // 0x000000014005FAB0
// Real FNV entry step inlined from the verified recursive hash body.
inline unsigned long long Hash_140C9BA80(const char* text){return *text?sub_000000014005FAB0(text+1,(0xCBF29CE484222325ULL^static_cast<unsigned char>(*text))*0x100000001B3ULL):0xCBF29CE484222325ULL;}
struct Buffer_1405E7EA0{char unknown0[16];void* pData;};
void sub_00000001405E7EA0(Buffer_1405E7EA0*,const void*,unsigned long long); // 0x00000001405E7EA0
struct IAllocator_415AEB00{virtual void Slot0();virtual void Slot1();virtual void Slot2();virtual void Slot3();virtual void Free(void*);};
struct IAllocator_0000000141527E90;
extern IAllocator_0000000141527E90 g_0000000141998D18;   // 0x0000000141998D18
struct Message_140C9BA80{unsigned long long type,event;void* pData;bool bFlag;~Message_140C9BA80(){if(pData)reinterpret_cast<IAllocator_415AEB00*>((char*)&g_0000000141998D18)->Free(pData);}};
struct UI;
struct UIVtbl_140C9BA80{void* slots[4];void(*Send)(UI*,Message_140C9BA80*);};
struct UI{UIVtbl_140C9BA80* pVtbl;};
extern UI* g_0000000141E076A8; // 0x0000000141E076A8
// 0x0000000140C9BA80
void sub_0000000140C9BA80(void* pUnused,int nCount){auto event=Hash_140C9BA80("UpdateNumCheckedItems");auto type=Hash_140C9BA80("LootFilterRuleDetailsPanelMessage");Message_140C9BA80 message;message.pData=nullptr;message.type=type;message.event=event;message.bFlag=false;sub_00000001405E7EA0(reinterpret_cast<Buffer_1405E7EA0*>(&message),&nCount,4);if(g_0000000141E076A8)g_0000000141E076A8->pVtbl->Send(g_0000000141E076A8,&message);}
