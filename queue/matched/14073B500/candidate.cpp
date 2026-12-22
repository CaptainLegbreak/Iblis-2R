// Blizzard::Telemetry::Fenway::Client::ItemRepaired::~ItemRepaired, as protoc wrote it in item_repaired.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "item_repaired.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ItemRepaired* ItemRepaired_default_instance_;   // 0x0000000141DDCDF8
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::ItemRepaired::SharedDtor() {
  if (this != ItemRepaired_default_instance_) {
    delete user_data_;
    delete item_details_;
    delete game_context_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::ItemRepaired::~ItemRepaired() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.ItemRepaired)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::ItemRepaired::ItemRepaired() {}

// 0x000000014073B500 thunk vdtor:Blizzard::Telemetry::Fenway::Client::ItemRepaired
