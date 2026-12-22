// iblis: std:c++17
extern "C" void* __cdecl memset(void* pDest, int nValue, unsigned long long nSize);
#pragma intrinsic(memset)
struct alignas(8) Entry_14051EE80 { char data[0x20];
 Entry_14051EE80(); // 0x000000014051EE80
};
struct sub_14051EFC0_Settings {
 bool bUnk0,bUnk1,bUnk2,bUnk3,bUnk4,bUnk5,bUnk6;
 int nUnk8; bool bUnkC; char nUnkD; int nUnk10; float fUnk14; int nUnk18,nUnk1C;
 char unk20[0xC];
 sub_14051EFC0_Settings(); // 0x000000014051EFC0
};
struct SettingsHeader_14051EF20 {
 int nCount; Entry_14051EE80* pEntries; int nSettingsCount; sub_14051EFC0_Settings* pSettings;
 int nFlags; unsigned char unk24; bool bFlag;
 __forceinline SettingsHeader_14051EF20() { memset(&pEntries, 0, sizeof(pEntries)); pSettings=nullptr; nCount=0; nSettingsCount=0; nFlags=0; bFlag=false; }
};
struct Settings_14051EF20 : SettingsHeader_14051EF20 {
 Entry_14051EE80 entries[64]; sub_14051EFC0_Settings settings[16];
 Settings_14051EF20();
};
// 0x000000014051EF20
Settings_14051EF20::Settings_14051EF20()
{
 pSettings=settings; pEntries=entries;
}






