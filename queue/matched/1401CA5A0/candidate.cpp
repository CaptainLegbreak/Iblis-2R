// Native SkillDesc range-line variant, based on the actual localized number/range append family.
struct StringView_1401A9400{const char* data;unsigned long long size;};
void* sub_0000000140477D70(const StringView_1401A9400*); // 0x0000000140477D70
extern void* g_00000001419018F8; // 0x00000001419018F8
void* sub_0000000140477C70(unsigned short wKey, void* pDefault);   // 0x0000000140477C70
unsigned long long sub_0000000140B4BB80(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140B4BB80
int sub_00000001401CFEF0(char*,const char*,...); // 0x00000001401CFEF0
namespace SkillDesc {static __declspec(noinline) unsigned short sub_00000001401C0220(int);}
// iblis: differs private return view keeps only native low16 string index; full helper body independently compared.
// Full verified203000 private noinline definition retains native call and real clobbers.
// 0x00000001401C0220
unsigned short SkillDesc::sub_00000001401C0220(int nIndex)
{
    switch (nIndex)
    {
    case 1:
        return 0x10A1;
    case 2:
        return 0x10A3;
    case 4:
        return 0x10A2;
    case 3:
        return 0x10C3;
    case 5:
        return 0x10A4;
    case 6:
        return 0xDC4;
    }
    return 0;
}
// 0x00000001401CA5A0
void sub_00000001401CA5A0(char* output,int minimum,int maximum,int element,unsigned short label){if(!label){label=(unsigned short)SkillDesc::sub_00000001401C0220(element);if(!label)return;}char text[32];if(!((!minimum&&!maximum)||minimum==maximum))sub_00000001401CFEF0(text,"%d-%d",minimum,maximum);else sub_00000001401CFEF0(text,"%d",minimum);sub_0000000140B4BB80(output, 2048, ((const char*)sub_0000000140477C70(label, g_00000001419018F8)));sub_0000000140B4BB80(output, 2048, text);StringView_1401A9400 view{"newline",7};sub_0000000140B4BB80(output, 2048, (const char*)sub_0000000140477D70(&view));}
