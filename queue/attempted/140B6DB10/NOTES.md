
## 2r-s48u (claude-cloud-l2), 2026-12-13 09:09:17

Same retry-under-__try shape as the verified 0x140B6DDB0 / 0x140B6F380 (filter funclet 0x1415AB220 calls
sub_0000000140B73EB0 with ++nAttempts; __except body Sleep(500)), with two extra pass-through arguments (rdx, r8)
for sub_0000000140B6E250. Everything matches except the reload of the homed arguments after Sleep at +0x4F:
original reloads rbx (pWorker, [rsp+0x60]) first, then r8 ([rsp+0x70]), then rdx ([rsp+0x68]); ours reloads r8, rdx,
then rbx. Tried: C++17, declaration order of the locals, a long long third parameter, return inside the __try
(97 bytes). Untried ideas: an inline wrapper or template taking the call as a lambda, different parameter types.
