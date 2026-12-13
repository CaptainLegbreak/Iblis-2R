struct DelayWidget {
    unsigned char pad[136];
    unsigned long start;
    unsigned long elapsed;
    bool enabled;
    bool timed;
    unsigned long long timestamp;
    bool running;
    unsigned char gap[87];
    int duration;
};
extern "C" __declspec(dllimport) unsigned long __stdcall GetTickCount();

// 0x00000001406C4D20
void sub_00000001406C4D20(DelayWidget* widget)
{
    if (widget->elapsed || !widget->enabled)
        return;
    unsigned long now = GetTickCount();
    float deadline = widget->start + 500.0f;
    if (now > deadline) {
        widget->elapsed = GetTickCount();
        widget->running = false;
    }
}
