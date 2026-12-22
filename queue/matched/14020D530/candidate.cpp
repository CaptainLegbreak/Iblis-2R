// Native SkillDesc range-line variant, based on the actual localized number/range append family.
struct StringView_1401EB9D0{const char* data;unsigned long long size;};
void* sub_00000001404C3C50(const StringView_1401EB9D0*); // 0x00000001404C3C50
extern void* g_00000001419F0968; // 0x00000001419F0968
void* sub_00000001404C3B50(unsigned short wKey, void* pDefault);   // 0x00000001404C3B50
unsigned long long sub_0000000140BC5F20(char* szDest, unsigned long long nSize, const char* szSource);   // 0x0000000140BC5F20
int sub_0000000140212F60(char*,const char*,...); // 0x0000000140212F60
namespace SkillDesc {static __declspec(noinline) unsigned short sub_0000000140203000(int);}
// iblis: differs private return view keeps only native low16 string index; full helper body independently compared.
// Full verified203000 private noinline definition retains native call and real clobbers.
// 0x0000000140203000
unsigned short SkillDesc::sub_0000000140203000(int nIndex)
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
// 0x000000014020D530
void sub_000000014020D530(char* output,int minimum,int maximum,int element,unsigned short label){if(!label){label=(unsigned short)SkillDesc::sub_0000000140203000(element);if(!label)return;}char text[32];if(!((!minimum&&!maximum)||minimum==maximum))sub_0000000140212F60(text,"%d-%d",minimum,maximum);else sub_0000000140212F60(text,"%d",minimum);sub_0000000140BC5F20(output, 2048, ((const char*)sub_00000001404C3B50(label, g_00000001419F0968)));sub_0000000140BC5F20(output, 2048, text);StringView_1401EB9D0 view{"newline",7};sub_0000000140BC5F20(output, 2048, (const char*)sub_00000001404C3C50(&view));}
