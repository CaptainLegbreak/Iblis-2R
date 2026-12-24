// iblis: std:c++17
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct alignas(8) Entry_1404B0B50 { char data[0x20];
 Entry_1404B0B50(); // 0x00000001404B0B50
};
struct sub_1404B0C90_Settings {
 bool bUnk0,bUnk1,bUnk2,bUnk3,bUnk4,bUnk5,bUnk6;
 int nUnk8; bool bUnkC; char nUnkD; int nUnk10; float fUnk14; int nUnk18,nUnk1C;
 char unk20[0xC];
 sub_1404B0C90_Settings(); // 0x00000001404B0C90
};
struct SettingsHeader_1404B0BF0 {
 int nCount; Entry_1404B0B50* pEntries; int nSettingsCount; sub_1404B0C90_Settings* pSettings;
 int nFlags; unsigned char unk24; bool bFlag;
 __forceinline SettingsHeader_1404B0BF0() { memset(&pEntries, 0, sizeof(pEntries)); pSettings=nullptr; nCount=0; nSettingsCount=0; nFlags=0; bFlag=false; }
};
struct Settings_1404B0BF0 : SettingsHeader_1404B0BF0 {
 Entry_1404B0B50 entries[64]; sub_1404B0C90_Settings settings[16];
 Settings_1404B0BF0();
};
// 0x00000001404B0BF0
Settings_1404B0BF0::Settings_1404B0BF0()
{
 pSettings=settings; pEntries=entries;
}






