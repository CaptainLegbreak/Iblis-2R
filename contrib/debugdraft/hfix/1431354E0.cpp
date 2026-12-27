// Written from the Debug code by contrib/translate.py; names without a source are placeholders.
// iblis: std:c++17
#include "D2Assert.h"

#define D2_ASSERT_TEXT(expr, text) \
    ((void)((expr) || ([](...) -> bool { \
        static D2AssertSite site = { __FILE__, __LINE__, "", "Assertion Failed", "BC_ASSERT: " text, true }; \
        return D2_ReportAssert(&site); }() && (__debugbreak(), 0))))

struct Object_14106F570;
struct Object_142B810B0_3;
struct Object_142B810B0_4;
struct Object_142C99E50;
struct ShaderManager;
struct Object_1431354E0;
struct Object_1431354E0_1;
struct Object_1431354E0_2;
struct Object_1431354E0_3;
struct Object_1431354E0_4;
struct Object_1431354E0_5;
struct Object_1431354E0_6;
struct Object_1431354E0_7;
struct Object_1431354E0_8;
struct Object_1431354E0_9;
struct Object_1431354E0
{
    char _unk0x00[0x18];
    unsigned char n18;                  // 0x18
    char _unk0x19[0x47];
    unsigned char n60;                  // 0x60
    char _unk0x61[0x27];
    unsigned char n88;                  // 0x88
    char _unk0x89[0x37];
    Object_1431354E0_4* pC0;            // 0xC0
    Object_1431354E0_5* pC8;            // 0xC8
    char _unk0xD0[0x2108];
    unsigned char n21E0;                // 0x21D8
};
struct Object_1431354E0_1
{
    void* _unk0x00[2];
};
struct Object_1431354E0_6
{
    char _unk0x00[0x2];
    unsigned char n02;                  // 0x02
    unsigned char n03;                  // 0x03
    unsigned char n04;                  // 0x04
    unsigned char n05;                  // 0x05
    char _unk0x06[0x2];
};
#pragma pack(push, 1)
struct Object_1431354E0_2
{
    void* p00;                          // 0x00
    Object_1431354E0_6 a08[11];
    unsigned char n60;                  // 0x60
    unsigned char n61;                  // 0x61
    char _unk0x62[0x2];
    unsigned char n64;                  // 0x64
    unsigned char n65;                  // 0x65
    unsigned char n66;                  // 0x66
    int n67;                            // 0x67
    int n6B;                            // 0x6B
    char _unk0x6F[0x1];
    int n70;                            // 0x70
    unsigned char a74[8];
    unsigned char n7C;                  // 0x7C
    char _unk0x7D[0x33];
    int nB0;                            // 0xB0
    char _unk0xB4[0x4];
    void* pB8;                          // 0xB8
    unsigned char nC0;                  // 0xC0
    char _unk0xC1[0x3F];
};
#pragma pack(pop)
struct Object_1431354E0_3
{
    char _unk0x00[0x260];
    unsigned char n260;                 // 0x260
    char _unk0x261[0x97F];
    void* pBE0;                         // 0xBE0
};
struct Object_1431354E0_4
{
    char _unk0x00[0x1E4];
    unsigned char n1E4;                 // 0x1E4
};
struct Object_1431354E0_5
{
    char _unk0x00[0x1E4];
    unsigned char n1E4;                 // 0x1E4
};
struct alignas(2) Object_1431354E0_7
{
    unsigned char n00;                  // 0x00
    unsigned char n01;                  // 0x01
    unsigned char n02;                  // 0x02
    unsigned char n03;                  // 0x03
};
struct alignas(2) Object_1431354E0_8
{
    unsigned char n00;                  // 0x00
    unsigned char n01;                  // 0x01
    unsigned char n02;                  // 0x02
    unsigned char n03;                  // 0x03
};
struct Object_1431354E0_9
{
    char _unk0x00[0x10];
    void* p10;                          // 0x10
};
struct Interface_1431354E0
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void* vf29(void*, void*, void*);
};

struct SharedRef_1407E4300
{
    ~SharedRef_1407E4300();   // 0x0000000142B6E9B0
    void* _unk0x00[1];
};
struct Temp_142B6E870
{
    ~Temp_142B6E870();   // 0x0000000142B6E870
    void* _unk0x00[1];
};
struct Class_1412CFB90
{
    void* operator=(void*);   // 0x00000001412CFB90
    void* _unk0x00[1];
};
struct Temp_1410668D0
{
    ~Temp_1410668D0();   // 0x00000001410668D0
    void* _unk0x00[1];
};
void* sub_000000014038F960();   // 0x000000014038F960
void* sub_000000014101EE10(void*, void*);   // 0x000000014101EE10
bool sub_000000014101F7F0(unsigned char*);   // 0x000000014101F7F0
void* sub_000000014106B4B0(void*);   // 0x000000014106B4B0
bool sub_000000014106F7E0(Object_14106F570*);   // 0x000000014106F7E0
void* sub_0000000142B63A00();   // 0x0000000142B63A00
void* sub_0000000142B6ECA0(void*, void*);   // 0x0000000142B6ECA0
bool sub_0000000142B6F6B0(void*);   // 0x0000000142B6F6B0
void* sub_0000000142B72160(ShaderManager*, void*, void*, void*);   // 0x0000000142B72160
void* sub_0000000142B76010(void*);   // 0x0000000142B76010
unsigned char* sub_0000000142B78350();   // 0x0000000142B78350
namespace Renderer { 
void* CreateRenderPipeline(Object_142B810B0_4*, void*, void*, Object_142B810B0_3*);   // 0x0000000142B810B0
}
void* sub_0000000142C99E50(Object_142C99E50*);   // 0x0000000142C99E50
void* sub_0000000142CA1670(void*, void*);   // 0x0000000142CA1670
void* FindOrLoadTexture(void*, void*, void*);   // 0x0000000142D775A0
void* sub_0000000142E77510();   // 0x0000000142E77510
void LogWrite(char const*, int, char const*, int, char const*, ...);   // 0x00000001437D6450

// 0x00000001431354E0
void sub_00000001431354E0(Object_1431354E0* pArg1, Object_1431354E0_9* pArg2, Object_1431354E0_3* pArg3)
{
    void* pLocal1 = sub_0000000142B63A00();
    Object_1431354E0_1 tLocal2;
    sub_0000000142B6ECA0(&pArg1->n18, sub_0000000142B72160((ShaderManager*)pLocal1, &tLocal2, (void*)"fullscreen_v", (void*)"smaa_morphological_antialiasing_p"));
    ((SharedRef_1407E4300*)(&tLocal2))->SharedRef_1407E4300::~SharedRef_1407E4300();
    Object_1431354E0_2 tLocal3;
    sub_0000000142C99E50((Object_142C99E50*)(&tLocal3));
    tLocal3.p00 = pArg3->pBE0;
    tLocal3.nB0 = 1;
    tLocal3.pB8 = sub_0000000142E77510();
    tLocal3.nC0 = 3;
    tLocal3.n70 = 1;
    tLocal3.a74[0] = pArg1->pC0->n1E4;
    tLocal3.n7C = pArg1->pC8->n1E4;
    tLocal3.a08[0].n02 = 1;
    tLocal3.a08[0].n05 = 0;
    tLocal3.a08[0].n03 = 4;
    tLocal3.a08[0].n04 = 5;
    tLocal3.n61 = 0;
    tLocal3.n60 = 0;
    tLocal3.n64 = 1;
    Object_1431354E0_7 tLocal4;
    tLocal4.n00 = 2;
    tLocal4.n01 = 0;
    tLocal4.n02 = 0;
    tLocal4.n03 = 0;
    tLocal3.n67 = *(int*)((char*)&tLocal4 + 0);
    Object_1431354E0_8 tLocal5;
    tLocal5.n00 = 2;
    tLocal5.n01 = 0;
    tLocal5.n02 = 0;
    tLocal5.n03 = 0;
    tLocal3.n6B = *(int*)((char*)&tLocal5 + 0);
    tLocal3.n65 = 8;
    tLocal3.n66 = 8;
    sub_000000014101EE10((char*)&tLocal3 + 128, (void*)"SMAA - Morphological Antialiasing Pipeline");
    void* pLocal6 = sub_0000000142B78350();
    void* pLocal7 = sub_0000000142B76010(&pArg1->n18);
    void* pLocal8;
    sub_0000000142CA1670(&pArg1->n60, Renderer::CreateRenderPipeline((Object_142B810B0_4*)pLocal6, &pLocal8, &tLocal3, (Object_142B810B0_3*)pLocal7));
    ((Temp_142B6E870*)(&pLocal8))->Temp_142B6E870::~Temp_142B6E870();
#line 544 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Render\\src\\smaa.cpp"
    D2_ASSERT_TEXT(sub_0000000142B6F6B0(&pArg1->n60), "m_pipelineMorphological");
    void* pLocal9;
#line 550 "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Render\\src\\smaa.cpp"
    D2_ASSERT_TEXT((sub_000000014101F7F0((unsigned char*)((Interface_1431354E0*)pArg2->p10)->vf29(&pLocal9, &pArg3->n260, &pArg1->n88)) || false), "false");
    void* pLocal10 = (void*)"data/hd/global/textures/smaa/SMAA_Texture.dds";
    void* pLocal11 = sub_000000014038F960();
    void* pLocal12;
    *(Class_1412CFB90*)(&pArg1->n21E0) = FindOrLoadTexture(pLocal11, &pLocal12, pLocal10);
    ((Temp_1410668D0*)(&pLocal12))->Temp_1410668D0::~Temp_1410668D0();
    if (!sub_000000014106F7E0((Object_14106F570*)sub_000000014106B4B0(&pArg1->n21E0)))
    {
        LogWrite("SMAAPass", 4, "D:\\jenkins\\workspace\\diablo2_pipeline\\Source\\D2Render\\src\\smaa.cpp", 565, "Failed to load %s. SMAA will not work correctly.", pLocal10);
    }
}
