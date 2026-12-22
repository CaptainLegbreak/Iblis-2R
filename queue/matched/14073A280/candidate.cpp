// Blizzard::Telemetry::Fenway::Client::ItemBought::New, as protoc wrote it in item_bought.pb.cc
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

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::ItemBought::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  item_details_ = NULL;
  game_context_ = NULL;
  purchase_price_ = GOOGLE_ULONGLONG(0);
  gamble_ = false;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::ItemBought::ItemBought()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.ItemBought)
}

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

// 0x000000014073A280
Blizzard::Telemetry::Fenway::Client::ItemBought* Blizzard::Telemetry::Fenway::Client::ItemBought::New() const {
  return new ItemBought;
}
