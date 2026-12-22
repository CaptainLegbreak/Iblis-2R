// Blizzard::Telemetry::Fenway::Client::ItemConsumed::New, as protoc wrote it in item_consumed.pb.cc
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

IBLIS_SHCTOR void Blizzard::Telemetry::Fenway::Client::ItemConsumed::SharedCtor() {
  _cached_size_ = 0;
  user_data_ = NULL;
  item_ = NULL;
  game_context_ = NULL;
  ::memset(_has_bits_, 0, sizeof(_has_bits_));
}

IBLIS_CTOR Blizzard::Telemetry::Fenway::Client::ItemConsumed::ItemConsumed()
  : ::google::protobuf::Message() {
  SharedCtor();
  // @@protoc_insertion_point(constructor:Blizzard.Telemetry.Fenway.Client.ItemConsumed)
}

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

// 0x0000000140D66A50
Blizzard::Telemetry::Fenway::Client::ItemConsumed* Blizzard::Telemetry::Fenway::Client::ItemConsumed::New() const {
  return new ItemConsumed;
}
