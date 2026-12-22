// entt::sink::disconnect<Candidate>(): removes the free function from the signal's listeners.
// iblis: std:c++17
#include <algorithm>
#include <utility>
#include <vector>

void sub_00000001401B3CF0(void* pPayload, void* pFirst, int nSecond);   // 0x00000001401B3CF0

// entt::delegate: a free function and the payload it is called with.
class Delegate_1401B1870
{
public:
    using Function = void (*)(const void*, void*, int);

    Delegate_1401B1870() noexcept : pfnCall(nullptr), pPayload(nullptr) {}
    Delegate_1401B1870(Function pfn) noexcept : pfnCall(pfn), pPayload(nullptr) {}
    bool operator==(const Delegate_1401B1870& other) const noexcept { return pfnCall == other.pfnCall && pPayload == other.pPayload; }

private:
    Function pfnCall;                   // 0x00
    const void* pPayload;               // 0x08
};


struct Signal_1401B1870
{
    std::vector<Delegate_1401B1870> aCalls;   // 0x00
};

struct Sink_1401B1870
{
    int nOffset;                        // 0x00
    Signal_1401B1870* pSignal;          // 0x08

    void Disconnect();
};

// 0x00000001401B1870
void Sink_1401B1870::Disconnect()
{
    auto& aCalls = pSignal->aCalls;
    Delegate_1401B1870 tCall((Delegate_1401B1870::Function)&sub_00000001401B3CF0);
    aCalls.erase(std::remove(aCalls.begin(), aCalls.end(), std::move(tCall)), aCalls.end());
}
