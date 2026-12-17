
## 2r-mkh0 (esk), 2026-12-17 01:40:07

Authenticated original-image guard; recovered pages excluded. Directallocation/fieldcleanup144B; actual placement constructor yields native160B and duplicated return epilogues. Sole remaining constructor phase: native LEA RCX vtable at+49 before6 qword zeros and storesvptr at+8D; ours keepszeroRAX, LEARAX at+73, storesvptrbeforeMOVRAXself. Movingvptrassignmentbeforezeros putsstoretooearly. Scalarpointerfieldsvolatile explicitlylabelled preserve6nativeindividualwrites; not recoveredclassidentity. Canonical190540 threeformalvoid* caller declaration retained. Source160pin retained as ctor160-vtable.cpp; no masking.
