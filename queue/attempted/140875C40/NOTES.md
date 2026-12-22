
## 2r-n5kt (claude), 2026-12-22 23:51:36Z

One pair of independent instructions in the other order: at +0xB1 the image saves rdi and then loads the resource pointer
(mov [rsp+0x248],rdi; mov rbx,[rsp+0x28]), ours loads first. Everything else is equal.
What made the rest equal: std::atomic<int> state with a relaxed load (0x1407BA2CD and 0x1407BB298 write it locked),
rapidjson's GenericObject and GenericArray wrappers around the class entry and the two lists, min over unsigned.
Tried for the order: the pointer through Get(), a reference, no local, an early return, a switch, an if with an
initialiser, the state through a member, the request through an inline helper by text and by reference.
