// From Iblis-Codex's sub_00472320_InitWeather (1.14d 0x00472320, Source/D2Client/Unknown_00472210.cpp). The six globals after the
// three arrays are named by address: their order in D2R's source is not known.
struct D2DataArrayStrc;

D2DataArrayStrc* DATAARRAYS_Create(const char* szName, int nCount, int nRecordSize);   // 0x0000000140A1E5E0
void DATAARRAYS_Initialize(D2DataArrayStrc* pArray);   // 0x0000000140A1EA50

extern "C" D2DataArrayStrc* gpWeatherParticles;   // 0x0000000142A455F0
extern "C" D2DataArrayStrc* gpWeatherSplashes;    // 0x0000000142A455E0
extern "C" D2DataArrayStrc* gpWeatherBubbles;     // 0x0000000142A455E8
extern "C" int gnPhaseLevel;                      // 0x0000000142A455FC
extern "C" int g_0000000142A45628;                // 0x0000000142A45628
extern "C" int g_0000000142A4562C;                // 0x0000000142A4562C
extern "C" int g_0000000142A45630;                // 0x0000000142A45630
extern "C" int g_0000000142A45614;                // 0x0000000142A45614
extern "C" int g_0000000142A45610;                // 0x0000000142A45610
extern "C" int g_0000000142A4561C;                // 0x0000000142A4561C
extern "C" int g_0000000142A45618;                // 0x0000000142A45618

// 0x00000001400F5620
void sub_00000001400F5620_InitWeather()
{
    gpWeatherParticles = DATAARRAYS_Create("Environment Particles", 0x100, 0x28);
    DATAARRAYS_Initialize(gpWeatherParticles);
    gnPhaseLevel = 0;
    gpWeatherSplashes = DATAARRAYS_Create("Environment Splashes", 0x200, 0x18);
    DATAARRAYS_Initialize(gpWeatherSplashes);
    gpWeatherBubbles = DATAARRAYS_Create("Environment Bubbles", 0x80, 0x18);
    DATAARRAYS_Initialize(gpWeatherBubbles);
    g_0000000142A45628 = 0;
    g_0000000142A4562C = 0;
    g_0000000142A45630 = 0;
    g_0000000142A45614 = 0x2A;
    g_0000000142A45610 = 0x2A;
    g_0000000142A4561C = 0xAA;
    g_0000000142A45618 = 0xAA;
}
