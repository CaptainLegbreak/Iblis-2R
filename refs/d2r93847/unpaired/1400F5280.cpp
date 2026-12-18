// Frees the three weather data arrays (particles, splashes, bubbles) through 0x140A1E7A0. Written from the
// disassembly.

struct D2DataArrayStrc;

void sub_0000000140A1E7A0(void* pBlock);   // 0x0000000140A1E7A0
extern "C" D2DataArrayStrc* gpWeatherParticles;   // 0x0000000142A455F0
extern "C" D2DataArrayStrc* gpWeatherSplashes;   // 0x0000000142A455E0
extern "C" D2DataArrayStrc* gpWeatherBubbles;   // 0x0000000142A455E8

// 0x00000001400F5280
void sub_00000001400F5280()
{
    sub_0000000140A1E7A0(gpWeatherParticles);
    sub_0000000140A1E7A0(gpWeatherSplashes);
    sub_0000000140A1E7A0(gpWeatherBubbles);
}
