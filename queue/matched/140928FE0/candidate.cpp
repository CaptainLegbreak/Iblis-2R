// The Debug build's source for this function (Iblis-2R-Debug 0x1431538F0) with the calls the Release build inlines
// written out; the asserts exist only in the Debug build.

struct Object_1431538F0;
struct Object_1431538F0
{
    void* p00;                          // 0x00
    void* p08;                          // 0x08
    float f10;                          // 0x10
    char _unk0x14[0x4];
    void* p18;                          // 0x18
    void* p20;                          // 0x20
    float f28;                          // 0x28
    float f2C;                          // 0x2C
    int n30;                            // 0x30
    int n34;                            // 0x34
    int n38;                            // 0x38
    float f3C;                          // 0x3C
    float f40;                          // 0x40
    char _unk0x44[0x4];
    void* p48;                          // 0x48
    void* p50;                          // 0x50
    void* p58;                          // 0x58
    int n60;                            // 0x60
    int n64;                            // 0x64
    int n68;                            // 0x68
    int n6C;                            // 0x6C
    int n70;                            // 0x70
    int n74;                            // 0x74
    int n78;                            // 0x78
    int n7C;                            // 0x7C
    int n80;                            // 0x80
    int n84;                            // 0x84
    int n88;                            // 0x88
    int n8C;                            // 0x8C
    float f90;                          // 0x90
    int n94;                            // 0x94
    int n98;                            // 0x98
    char _unk0x9C[0x4];
    long long aA0[16];
    int n120;                           // 0x120
    char _unk0x124[0x4];
    void* p128;                         // 0x128
    void* p130;                         // 0x130
    void* p138;                         // 0x138
    void* p140;                         // 0x140
    void* p148;                         // 0x148
    float f150;                         // 0x150
    char _unk0x154[0x4];
    void* p158;                         // 0x158
    void* p160;                         // 0x160
};

struct Object_00000001414AA080;
void sub_00000001414AA080(Object_00000001414AA080*, void*, void*);   // 0x00000001414AA080
static __forceinline void Call_sub_00000001414AA080(void* a0, void* a1, void* a2) { sub_00000001414AA080((Object_00000001414AA080*)a0, (void*)a1, (void*)a2); }
struct Object_00000001414AA0E0;
void sub_00000001414AA0E0(Object_00000001414AA0E0*, void*, float);   // 0x00000001414AA0E0
static __forceinline void Call_sub_00000001414AA0E0(void* a0, void* a1, float a2) { sub_00000001414AA0E0((Object_00000001414AA0E0*)a0, (void*)a1, a2); }
struct Object_00000001414AA130;
void sub_00000001414AA130(Object_00000001414AA130*, void*, int);   // 0x00000001414AA130
static __forceinline void Call_sub_00000001414AA130(void* a0, void* a1, int a2) { sub_00000001414AA130((Object_00000001414AA130*)a0, (void*)a1, a2); }
struct Object_00000001414AA190;
void sub_00000001414AA190(Object_00000001414AA190*, void*, int);   // 0x00000001414AA190
static __forceinline void Call_sub_00000001414AA190(void* a0, void* a1, int a2) { sub_00000001414AA190((Object_00000001414AA190*)a0, (void*)a1, a2); }
int sub_00000001414AA970(void*, void*, void*, void*);   // 0x00000001414AA970
static __forceinline int Call_sub_00000001414AA970(void* a0, void* a1, void* a2, int a3) { return (int)sub_00000001414AA970((void*)a0, (void*)a1, (void*)a2, (void*)(unsigned long long)a3); }

// 0x0000000140928FE0
int sub_0000000140928FE0(void* pArg1, void* pArg2, void* pArg3, Object_1431538F0* pArg4)
{
    Call_sub_00000001414AA080(pArg3, (void*)"Color", pArg4->p00);
    Call_sub_00000001414AA080(pArg3, (void*)"Output", pArg4->p08);
    Call_sub_00000001414AA080(pArg3, (void*)"Depth", pArg4->p18);
    Call_sub_00000001414AA080(pArg3, (void*)"MotionVectors", pArg4->p20);
    Call_sub_00000001414AA0E0(pArg3, (void*)"Jitter.Offset.X", pArg4->f28);
    Call_sub_00000001414AA0E0(pArg3, (void*)"Jitter.Offset.Y", pArg4->f2C);
    Call_sub_00000001414AA0E0(pArg3, (void*)"Sharpness", pArg4->f10);
    Call_sub_00000001414AA130(pArg3, (void*)"Reset", pArg4->n38);
    Call_sub_00000001414AA0E0(pArg3, (void*)"MV.Scale.X", pArg4->f3C == 0.0f ? 1.0f : pArg4->f3C);
    Call_sub_00000001414AA0E0(pArg3, (void*)"MV.Scale.Y", pArg4->f40 == 0.0f ? 1.0f : pArg4->f40);
    Call_sub_00000001414AA080(pArg3, (void*)"TransparencyMask", pArg4->p48);
    Call_sub_00000001414AA080(pArg3, (void*)"ExposureTexture", pArg4->p50);
    Call_sub_00000001414AA080(pArg3, (void*)"DLSS.Input.Bias.Current.Color.Mask", pArg4->p58);
    Call_sub_00000001414AA080(pArg3, (void*)"GBuffer.Albedo", (void*)pArg4->aA0[0]);
    Call_sub_00000001414AA080(pArg3, (void*)"GBuffer.Roughness", (void*)pArg4->aA0[1]);
    Call_sub_00000001414AA080(pArg3, (void*)"GBuffer.Metallic", (void*)pArg4->aA0[2]);
    Call_sub_00000001414AA080(pArg3, (void*)"GBuffer.Specular", (void*)pArg4->aA0[3]);
    Call_sub_00000001414AA080(pArg3, (void*)"GBuffer.Subsurface", (void*)pArg4->aA0[4]);
    Call_sub_00000001414AA080(pArg3, (void*)"GBuffer.Normals", (void*)pArg4->aA0[5]);
    Call_sub_00000001414AA080(pArg3, (void*)"GBuffer.ShadingModelId", (void*)pArg4->aA0[6]);
    Call_sub_00000001414AA080(pArg3, (void*)"GBuffer.MaterialId", (void*)pArg4->aA0[7]);
    Call_sub_00000001414AA080(pArg3, (void*)"GBuffer.Attrib.8", (void*)pArg4->aA0[8]);
    Call_sub_00000001414AA080(pArg3, (void*)"GBuffer.Attrib.9", (void*)pArg4->aA0[9]);
    Call_sub_00000001414AA080(pArg3, (void*)"GBuffer.Attrib.10", (void*)pArg4->aA0[10]);
    Call_sub_00000001414AA080(pArg3, (void*)"GBuffer.Attrib.11", (void*)pArg4->aA0[11]);
    Call_sub_00000001414AA080(pArg3, (void*)"GBuffer.Attrib.12", (void*)pArg4->aA0[12]);
    Call_sub_00000001414AA080(pArg3, (void*)"GBuffer.Attrib.13", (void*)pArg4->aA0[13]);
    Call_sub_00000001414AA080(pArg3, (void*)"GBuffer.Attrib.14", (void*)pArg4->aA0[14]);
    Call_sub_00000001414AA080(pArg3, (void*)"GBuffer.Attrib.15", (void*)pArg4->aA0[15]);
    Call_sub_00000001414AA190(pArg3, (void*)"TonemapperType", pArg4->n120);
    Call_sub_00000001414AA080(pArg3, (void*)"MotionVectors3D", pArg4->p128);
    Call_sub_00000001414AA080(pArg3, (void*)"IsParticleMask", pArg4->p130);
    Call_sub_00000001414AA080(pArg3, (void*)"AnimatedTextureMask", pArg4->p138);
    Call_sub_00000001414AA080(pArg3, (void*)"DepthHighRes", pArg4->p140);
    Call_sub_00000001414AA080(pArg3, (void*)"Position.ViewSpace", pArg4->p148);
    Call_sub_00000001414AA0E0(pArg3, (void*)"FrameTimeDeltaInMsec", pArg4->f150);
    Call_sub_00000001414AA080(pArg3, (void*)"RayTracingHitDistance", pArg4->p158);
    Call_sub_00000001414AA080(pArg3, (void*)"MotionVectorsReflection", pArg4->p160);
    Call_sub_00000001414AA190(pArg3, (void*)"DLSS.Input.Color.Subrect.Base.X", pArg4->n60);
    Call_sub_00000001414AA190(pArg3, (void*)"DLSS.Input.Color.Subrect.Base.Y", pArg4->n64);
    Call_sub_00000001414AA190(pArg3, (void*)"DLSS.Input.Depth.Subrect.Base.X", pArg4->n68);
    Call_sub_00000001414AA190(pArg3, (void*)"DLSS.Input.Depth.Subrect.Base.Y", pArg4->n6C);
    Call_sub_00000001414AA190(pArg3, (void*)"DLSS.Input.MV.Subrect.Base.X", pArg4->n70);
    Call_sub_00000001414AA190(pArg3, (void*)"DLSS.Input.MV.Subrect.Base.Y", pArg4->n74);
    Call_sub_00000001414AA190(pArg3, (void*)"DLSS.Input.Translucency.Subrect.Base.X", pArg4->n78);
    Call_sub_00000001414AA190(pArg3, (void*)"DLSS.Input.Translucency.Subrect.Base.Y", pArg4->n7C);
    Call_sub_00000001414AA190(pArg3, (void*)"DLSS.Input.Bias.Current.Color.Subrect.Base.X", pArg4->n80);
    Call_sub_00000001414AA190(pArg3, (void*)"DLSS.Input.Bias.Current.Color.Subrect.Base.Y", pArg4->n84);
    Call_sub_00000001414AA190(pArg3, (void*)"DLSS.Output.Subrect.Base.X", pArg4->n88);
    Call_sub_00000001414AA190(pArg3, (void*)"DLSS.Output.Subrect.Base.Y", pArg4->n8C);
    Call_sub_00000001414AA190(pArg3, (void*)"DLSS.Render.Subrect.Dimensions.Width", pArg4->n30);
    Call_sub_00000001414AA190(pArg3, (void*)"DLSS.Render.Subrect.Dimensions.Height", pArg4->n34);
    Call_sub_00000001414AA0E0(pArg3, (void*)"DLSS.Pre.Exposure", pArg4->f90 == 0.0f ? 1.0f : pArg4->f90);
    Call_sub_00000001414AA130(pArg3, (void*)"DLSS.Indicator.Invert.X.Axis", pArg4->n94);
    Call_sub_00000001414AA130(pArg3, (void*)"DLSS.Indicator.Invert.Y.Axis", pArg4->n98);
    return Call_sub_00000001414AA970(pArg1, pArg2, pArg3, 0);
}
