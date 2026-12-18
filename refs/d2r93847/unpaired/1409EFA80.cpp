// 0x00000001409EFA80  Fog\src\platform\desktop_steam\PlatformServicesDesktopSteam.cpp
// D2R-only (platform): the Steam overlay callback only logs that it fired.

struct GameOverlayActivated_t;

struct PlatformServicesDesktopSteam
{
    void OnGameOverlayActivated(GameOverlayActivated_t* pCallback);
};

void sub_000000014123B050_Log(const char* szChannel, int nLevel, const char* szFile, int nLine, const char* szFormat, ...);   // 0x000000014123B050

// 0x00000001409EFA80
void PlatformServicesDesktopSteam::OnGameOverlayActivated(GameOverlayActivated_t* pCallback)
{
    sub_000000014123B050_Log("PlatformServices", 1, "Fog\\src\\platform\\desktop_steam\\PlatformServicesDesktopSteam.cpp", 112, "OnGameOverlayActivated");
}
