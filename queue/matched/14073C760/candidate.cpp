// Blizzard::Telemetry::Fenway::Client::ItemSold::~ItemSold, as protoc wrote it in item_sold.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "item_sold.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ItemSold* ItemSold_default_instance_;   // 0x0000000141DDCE00
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::ItemSold::SharedDtor() {
  if (this != ItemSold_default_instance_) {
    delete user_data_;
    delete item_details_;
    delete game_context_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::ItemSold::~ItemSold() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.ItemSold)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::ItemSold::ItemSold() {}

// 0x000000014073C760 thunk vdtor:Blizzard::Telemetry::Fenway::Client::ItemSold
