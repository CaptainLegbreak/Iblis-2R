// entt::sink::disconnect<Candidate>(): removes the free function from the signal's listeners.
// iblis: std:c++17
#include <algorithm>
#include <utility>
#include <vector>

void sub_00000001406F64B0(void* pPayload, void* pFirst, int nSecond);   // 0x00000001406F64B0

// entt::delegate: a free function and the payload it is called with.
class Delegate_1406F6410
{
public:
    using Function = void (*)(const void*, void*, int);

    Delegate_1406F6410() noexcept : pfnCall(nullptr), pPayload(nullptr) {}
    Delegate_1406F6410(Function pfn) noexcept : pfnCall(pfn), pPayload(nullptr) {}
    bool operator==(const Delegate_1406F6410& other) const noexcept { return pfnCall == other.pfnCall && pPayload == other.pPayload; }

private:
    Function pfnCall;                   // 0x00
    const void* pPayload;               // 0x08
};


struct Signal_1406F6410
{
    std::vector<Delegate_1406F6410> aCalls;   // 0x00
};

struct Sink_1406F6410
{
    int nOffset;                        // 0x00
    Signal_1406F6410* pSignal;          // 0x08

    void Disconnect();
};

// 0x00000001406F6410
void Sink_1406F6410::Disconnect()
{
    auto& aCalls = pSignal->aCalls;
    Delegate_1406F6410 tCall((Delegate_1406F6410::Function)&sub_00000001406F64B0);
    aCalls.erase(std::remove(aCalls.begin(), aCalls.end(), std::move(tCall)), aCalls.end());
}
