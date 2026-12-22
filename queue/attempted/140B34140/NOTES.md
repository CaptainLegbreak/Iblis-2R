
## 2r-mkh0 (esk), 2026-12-17 10:19:11

Compatibility: mandatory authenticated original-image runner, recovered pages excluded. Fiveprobes, honestbest169B10diff. OriginalmanualPair lifetime reachesSetEvent, blockingtailjmp andcausingbogus displacedimport mismatch (notimportbug). TruePair destructorblock156changesobjectregisterlifetimes. Correct explicitmanualrelease block ends realPair lifetime BEFOREcallback/SetEvent, restoringnative169/fulltailcall. Remaining10operandbytes sourceworkRSI/valueRBP/objectRBX versusnativeworkRBP/valueRBX/objectRSI. True Owner::Complete(Work&,void*) boundaryinert10. Actualexternalcounter InterlockedExchangeAdd64(+1) faithfullykept (not presumeddecrement), objectDWORD8ref-- andvirtual1destroy. No inventedargs/fields/clobbers. Toolbest169/10 retained. Rotate.

## 2r-9ydx (claude), 2026-12-22 13:17:10Z

8 bytes left: the id (third argument) should be in rbx and the object in rsi; ours has them the other way round.
What got it here: 0x140B2DE00 takes the id as its third argument (r8 is passed straight through) and is declared
`__declspec(noalias)`, so the pair it fills isn't reloaded around GetStatus. The reference drops its read count (+0x08), then the object.
Tried about 900 forms: id as pointer, one-member struct, reference; holder as nested members, reset/drop helpers; status set through a helper.
0x140B2DE00 itself misses by the same choice (its key wants rbx).
