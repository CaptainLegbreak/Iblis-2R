
## 2r-38pl (claude-cloud), 2026-12-14 17:24:37

- Copy ctor of a pair of messages. Every store and call matches; only the lea rdx,[rbx+0x28] for the second merge's source lands one store early (before the vtable store) in every form tried: plain stores, inline helper, placement-new ctors with a metadata base and a vtable-setting middle base.
