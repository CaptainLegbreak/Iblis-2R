// Blizzard::Telemetry::Fenway::Client::ItemConsumed::~ItemConsumed, as protoc wrote it in item_consumed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "item_consumed.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ItemConsumed* ItemConsumed_default_instance_;   // 0x0000000141DEB868
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::ItemConsumed::SharedDtor() {
  if (this != ItemConsumed_default_instance_) {
    delete user_data_;
    delete item_;
    delete game_context_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::ItemConsumed::~ItemConsumed() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.ItemConsumed)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::ItemConsumed::ItemConsumed() {}

// 0x0000000140D66990 thunk vdtor:Blizzard::Telemetry::Fenway::Client::ItemConsumed
