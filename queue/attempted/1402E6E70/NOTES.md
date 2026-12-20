
## 2r-mkh0 (esk), 2026-12-19 23:27:27

# InitializeDrlgCoordList1402E6E70

Full primary DrlgLogic.cpp639 +MarkWall331/Flood201/SetCoord400. Independent fullPresetAddTiles2E9CF0 and exactRoom2C8F10 role. Actualfour inputs(Room*,Grid*types,Grid*floor,Grid*walls), no dataset. Allsix source-known logical APIs opaque, source actual processedflag28/hiddenflag29, Context56 fields pointers0..28,next30,flags34; LogicalInfo96 flags0/count4/Grid8/Grid30/list58. Tile72 flags18 and coord10; RoomlogicalA8. No unknown/protected/network bodywork.

Four bounded bodies: first860 with explicitGrid gap14 int (discarded), naturalalignment+fieldwiseGrid ctor gives844 but changed stacklayout; grouped leading16B constructor values (defined struct4ints, mirroring matched29DB50 leadingvalue-group) gives844/77 actualbytes. Ordinary vs forceinline fullFlood is inert844/77. Final retained grouped-header source: nativeContextRsp48/info40/height38 versus oursContextRsp38/info78/height70. Other observed differences are associated setup-store ordering; hotwall mask/rowloops/floodbitlogic/helpercalls/finaltilecoord loop have native instruction shapes. Not a trivial77-byte-local change; no EQUAL/helperparity claims. No barriers/qualifiers/flags/extrauses/falsefieldextent.

Useful new positivelysourceidentified children:2E64B0 AllocLogicalRoomInfo actualoneRoom*→Info* (primary250), offered0406;2E6980 MarkBlockingTiles(Room*,Grid*) source360;2E62A0 SetTileGridFlags recursivefill(Context*,x,y,direction) fullsource preceding201;2E6B40 AssignCoordListsForGrids(Room*,Info*) source424;2E6840 MergeCoordListsWithNearRooms(Room*) source613. Auditcallee scopes/histories individually beforeclaims; catalog notblanketeligibility.
