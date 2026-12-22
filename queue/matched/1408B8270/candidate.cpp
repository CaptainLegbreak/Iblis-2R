// entt::sink::disconnect<Candidate>(): removes the free function from the signal's listeners.
// iblis: std:c++17
#include <algorithm>
#include <utility>
#include <vector>

void sub_00000001408B8310(void* pPayload, void* pFirst, int nSecond);   // 0x00000001408B8310

// entt::delegate: a free function and the payload it is called with.
class Delegate_1408B8270
{
public:
    using Function = void (*)(const void*, void*, int);

    Delegate_1408B8270() noexcept : pfnCall(nullptr), pPayload(nullptr) {}
    Delegate_1408B8270(Function pfn) noexcept : pfnCall(pfn), pPayload(nullptr) {}
    bool operator==(const Delegate_1408B8270& other) const noexcept { return pfnCall == other.pfnCall && pPayload == other.pPayload; }

private:
    Function pfnCall;                   // 0x00
    const void* pPayload;               // 0x08
};


struct Signal_1408B8270
{
    std::vector<Delegate_1408B8270> aCalls;   // 0x00
};

struct Sink_1408B8270
{
    int nOffset;                        // 0x00
    Signal_1408B8270* pSignal;          // 0x08

    void Disconnect();
};

// 0x00000001408B8270
void Sink_1408B8270::Disconnect()
{
    auto& aCalls = pSignal->aCalls;
    Delegate_1408B8270 tCall((Delegate_1408B8270::Function)&sub_00000001408B8310);
    aCalls.erase(std::remove(aCalls.begin(), aCalls.end(), std::move(tCall)), aCalls.end());
}
