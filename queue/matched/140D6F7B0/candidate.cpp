// Blizzard::Telemetry::Fenway::Client::ItemIdentified::~ItemIdentified, as protoc wrote it in item_identified.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "item_identified.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ItemIdentified* ItemIdentified_default_instance_;   // 0x0000000141DEB8B0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::ItemIdentified::SharedDtor() {
  if (this != ItemIdentified_default_instance_) {
    delete user_data_;
    delete item_;
    delete game_context_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::ItemIdentified::~ItemIdentified() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.ItemIdentified)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::ItemIdentified::ItemIdentified() {}

// 0x0000000140D6F7B0 thunk vdtor:Blizzard::Telemetry::Fenway::Client::ItemIdentified
