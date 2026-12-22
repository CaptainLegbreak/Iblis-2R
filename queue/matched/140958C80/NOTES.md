# 0x140958C80
EQUAL. Session teardown: clears a 3-pointer range at +0xA40, releases the object at +0xA80 (0x14098EB40), resets the shared reference at +0xF60, hands the payload at +0xF78 to the context registry (id 11), resets the buffer at +0xF70, clears two ranges at +0x9D8/+0x9F8, then the two sub-states at +0x5E8 and +0xF98.
The store order only matches when each group is an inline Clear/Reset on a small struct (otherwise MSVC hoists the context load or sinks the buffer store).
