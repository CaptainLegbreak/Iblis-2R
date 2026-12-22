// Blizzard::Telemetry::Fenway::Client::ItemBought::~ItemBought, as protoc wrote it in item_bought.pb.cc
// (Source/Proto/README.md; drafted by tools/protogen.py).
// The switches below are what link-time code generation did here, not part of the source.
#define IBLIS_LOCAL
#include "item_bought.pb.h"
#include "google/protobuf/generated_ltcg.h"

namespace Blizzard {
namespace Telemetry {
namespace Fenway {
namespace Client {
// written by this file alone (protobuf_AddDesc), which whole-program optimisation knew
static ItemBought* ItemBought_default_instance_;   // 0x0000000141DDCDF0
}  // namespace Client
}  // namespace Fenway
}  // namespace Telemetry
}  // namespace Blizzard

IBLIS_SHDTOR void Blizzard::Telemetry::Fenway::Client::ItemBought::SharedDtor() {
  if (this != ItemBought_default_instance_) {
    delete user_data_;
    delete item_details_;
    delete game_context_;
  }
}

IBLIS_DTOR Blizzard::Telemetry::Fenway::Client::ItemBought::~ItemBought() {
  // @@protoc_insertion_point(destructor:Blizzard.Telemetry.Fenway.Client.ItemBought)
  SharedDtor();
}

// the constructor makes the compiler emit the vtable and its deleting destructor (a helper: not compared)
Blizzard::Telemetry::Fenway::Client::ItemBought::ItemBought() {}

// 0x000000014073A1C0 thunk vdtor:Blizzard::Telemetry::Fenway::Client::ItemBought
