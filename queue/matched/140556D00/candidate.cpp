// entt::sink::disconnect<Candidate>(): removes the free function from the signal's listeners.
// iblis: std:c++17
#include <algorithm>
#include <utility>
#include <vector>

void sub_0000000140556DA0();   // 0x0000000140556DA0

// entt::delegate: a free function and the payload it is called with.
class Delegate_140556D00
{
public:
    using Function = void (*)(const void*, void*, int);

    Delegate_140556D00() noexcept : pfnCall(nullptr), pPayload(nullptr) {}
    Delegate_140556D00(Function pfn) noexcept : pfnCall(pfn), pPayload(nullptr) {}
    Delegate_140556D00(Function pfn, const void* pPayloadIn) noexcept : pfnCall(pfn), pPayload(pPayloadIn) {}
    bool operator==(const Delegate_140556D00& other) const noexcept { return pfnCall == other.pfnCall && pPayload == other.pPayload; }

private:
    Function pfnCall;                   // 0x00
    const void* pPayload;               // 0x08
};


struct Signal_140556D00
{
    std::vector<Delegate_140556D00> aCalls;   // 0x00
};

struct Sink_140556D00
{
    int nOffset;                        // 0x00
    Signal_140556D00* pSignal;          // 0x08

    void Disconnect(const void* pPayload);
};

// 0x0000000140556D00
void Sink_140556D00::Disconnect(const void* pPayload)
{
    auto& aCalls = pSignal->aCalls;
    Delegate_140556D00 tCall((Delegate_140556D00::Function)&sub_0000000140556DA0, pPayload);
    aCalls.erase(std::remove(aCalls.begin(), aCalls.end(), std::move(tCall)), aCalls.end());
}
