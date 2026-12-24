// entt::sink::disconnect<Candidate>(): removes the free function from the signal's listeners.
// iblis: std:c++17
#include <algorithm>
#include <utility>
#include <vector>

void sub_00000001401763A0(void* pPayload, void* pFirst, int nSecond);   // 0x00000001401763A0

// entt::delegate: a free function and the payload it is called with.
class Delegate_140173F20
{
public:
    using Function = void (*)(const void*, void*, int);

    Delegate_140173F20() noexcept : pfnCall(nullptr), pPayload(nullptr) {}
    Delegate_140173F20(Function pfn) noexcept : pfnCall(pfn), pPayload(nullptr) {}
    bool operator==(const Delegate_140173F20& other) const noexcept { return pfnCall == other.pfnCall && pPayload == other.pPayload; }

private:
    Function pfnCall;                   // 0x00
    const void* pPayload;               // 0x08
};


struct Signal_140173F20
{
    std::vector<Delegate_140173F20> aCalls;   // 0x00
};

struct Sink_140173F20
{
    int nOffset;                        // 0x00
    Signal_140173F20* pSignal;          // 0x08

    void Disconnect();
};

// 0x0000000140173F20
void Sink_140173F20::Disconnect()
{
    auto& aCalls = pSignal->aCalls;
    Delegate_140173F20 tCall((Delegate_140173F20::Function)&sub_00000001401763A0);
    aCalls.erase(std::remove(aCalls.begin(), aCalls.end(), std::move(tCall)), aCalls.end());
}
