// Blizzard::Telemetry::Fenway::Client::ItemSold::New, as protoc wrote it in item_sold.pb.cc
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

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::ItemSold::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  item_details_ = NULL;
  game_context_ = NULL;
  sell_price_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::ItemSold::ItemSold()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.ItemSold)
}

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

// 0x000000014073C820
Blizzard::Telemetry::Fenway::Client::ItemSold* Blizzard::Telemetry::Fenway::Client::ItemSold::New() const {
  return new ItemSold;
}
