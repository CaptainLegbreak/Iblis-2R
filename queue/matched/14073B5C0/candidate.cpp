// Blizzard::Telemetry::Fenway::Client::ItemRepaired::New, as protoc wrote it in item_repaired.pb.cc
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

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::ItemRepaired::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  item_details_ = NULL;
  game_context_ = NULL;
  repair_cost_ = GOOGLE_ULONGLONG(0);
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::ItemRepaired::ItemRepaired()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.ItemRepaired)
}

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

// 0x000000014073B5C0
Blizzard::Telemetry::Fenway::Client::ItemRepaired* Blizzard::Telemetry::Fenway::Client::ItemRepaired::New() const {
  return new ItemRepaired;
}
