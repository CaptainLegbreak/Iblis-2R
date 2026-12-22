// Blizzard::Telemetry::Fenway::Client::ItemSocketed::~ItemSocketed, as protoc wrote it in item_socketed.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "item_socketed.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ItemSocketed* ItemSocketed_default_instance_;   // 0x0000000141DEB8B8
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::ItemSocketed::SharedDtor() {
  if (this != ItemSocketed_default_instance_) {
    delete user_data_;
    delete item_;
    delete game_context_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::ItemSocketed::~ItemSocketed() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.ItemSocketed)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::ItemSocketed::ItemSocketed() {}

// 0x0000000140D70710 thunk vdtor:Blizzard::Telemetry::Fenway::Client::ItemSocketed
