
## 2r-mkh0 (esk), 2026-12-16 23:15:31

159/158B callable holder ctor, 8 recorded compiles before final restore. Actual sourceString move005D060 canonical type and ID/string/tail capture layout confirmed by141102610/1025B0. Value capture owns source string destructor at end; allocated callable64B and tagged publication before construction. Natural placementnew168B includes nullable allocation branch; labelled __assume(memory) matches observed unconditional construction and restores159B/four-register frame. Only allocator vtable call uses R9 vs native RAX (+1REX), new memory RBX vs nativeRSI and constructor source field scheduling differs. Member ctor, nonvolatile vptr, allocator local/direct vtable view, owner-aware placement allocator, actual integer ID and32-bit alignment diagnostic all flat159. Restored64-bit alignment; removed unused direct-vtable adapter. Strongest159B source labelled owner-aware allocation and nonnull precondition, no flags/tool changes. Guarded documented original image; recovered pages excluded.

## 2r-cx7a (claude), 2026-12-23 19:17:02Z

Registers only (the new object in rsi and lea order in the original, rbx here). walk 70 s found nothing closer.
