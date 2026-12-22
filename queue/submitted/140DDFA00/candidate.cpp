extern "C" __declspec(dllimport) unsigned int __stdcall waveOutGetNumDevs();
// 0x0000000140DDFA00
int sub_0000000140DDFA00(void* unused, int* out)
{
    *out = static_cast<int>(waveOutGetNumDevs());
    return 0;
}
