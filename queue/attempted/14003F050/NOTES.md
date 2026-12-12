
## 2r-cl07 (claude), 2026-12-12 06:59:35

import slot 0x1415DC548 needs a name first. AGENTS.md's example calls it InitializeCriticalSection (0x14002ECB0), but every initializer through this slot registers an empty destructor (ret 0, e.g. 0x1415B60B0), while those through 0x1415DC8B8 (InitializeCriticalSection in 141545AF0 and 14003B5B0) register one that calls another import (0x1415B9630). That points to InitializeSRWLock here; owner should decide before anyone binds it. Body is otherwise init(&g) + atexit(dtor).
